#include "LsfgSupport.hpp"

#include <lsfg_3_1.hpp>
#include <lsfg_3_1p.hpp>
#include <pe-parse/parse.h>

#include <algorithm>
#include <array>
#include <cerrno>
#include <cstdio>
#include <cstring>
#include <exception>
#include <fstream>
#include <dlfcn.h>
#include <sys/stat.h>
#include <unordered_map>
#include <vector>

#include <android/log.h>

#define LSFG_LOGI(...)                                                         \
  __android_log_print(ANDROID_LOG_INFO, "MoonlightLSFG", __VA_ARGS__)
#define LSFG_LOGE(...)                                                         \
  __android_log_print(ANDROID_LOG_ERROR, "MoonlightLSFG", __VA_ARGS__)

namespace {

using AllocateAhb = int (*)(const AHardwareBuffer_Desc *, AHardwareBuffer **);
using ReleaseAhb = void (*)(AHardwareBuffer *);
AllocateAhb allocateAhb = nullptr;
ReleaseAhb releaseAhb = nullptr;

bool loadAhbFunctions() {
  static void *androidLibrary = dlopen("libandroid.so", RTLD_NOW | RTLD_LOCAL);
  if (!androidLibrary)
    return false;
  if (!allocateAhb)
    allocateAhb = reinterpret_cast<AllocateAhb>(
        dlsym(androidLibrary, "AHardwareBuffer_allocate"));
  if (!releaseAhb)
    releaseAhb = reinterpret_cast<ReleaseAhb>(
        dlsym(androidLibrary, "AHardwareBuffer_release"));
  return allocateAhb && releaseAhb;
}

constexpr std::array<uint32_t, 48> kBaseResourceIds = {
    255, 256, 257, 258, 259, 260, 261, 262, 263, 264, 265, 266,
    267, 268, 269, 270, 271, 272, 273, 274, 275, 276, 277, 278,
    279, 280, 281, 282, 283, 284, 285, 286, 287, 288, 289, 290,
    291, 292, 293, 294, 295, 296, 297, 298, 299, 300, 301, 302,
};
constexpr uint32_t kFp16Offset = 49;
constexpr uint32_t kFp32Offset = 98;
constexpr uint32_t kSpirvMagic = 0x07230203u;

const std::unordered_map<std::string, uint32_t> kShaderIds = {
    {"mipmaps", 255},   {"alpha[0]", 267}, {"alpha[1]", 268},
    {"alpha[2]", 269},  {"alpha[3]", 270}, {"beta[0]", 275},
    {"beta[1]", 276},   {"beta[2]", 277},  {"beta[3]", 278},
    {"beta[4]", 279},   {"gamma[0]", 257}, {"gamma[1]", 259},
    {"gamma[2]", 260},  {"gamma[3]", 261}, {"gamma[4]", 262},
    {"delta[0]", 257},  {"delta[1]", 263}, {"delta[2]", 264},
    {"delta[3]", 265},  {"delta[4]", 266}, {"delta[5]", 258},
    {"delta[6]", 271},  {"delta[7]", 272}, {"delta[8]", 273},
    {"delta[9]", 274},  {"generate", 256},
    {"p_mipmaps", 255}, {"p_alpha[0]", 290}, {"p_alpha[1]", 291},
    {"p_alpha[2]", 292}, {"p_alpha[3]", 293}, {"p_beta[0]", 298},
    {"p_beta[1]", 299}, {"p_beta[2]", 300}, {"p_beta[3]", 301},
    {"p_beta[4]", 302}, {"p_gamma[0]", 280}, {"p_gamma[1]", 282},
    {"p_gamma[2]", 283}, {"p_gamma[3]", 284}, {"p_gamma[4]", 285},
    {"p_delta[0]", 280}, {"p_delta[1]", 286}, {"p_delta[2]", 287},
    {"p_delta[3]", 288}, {"p_delta[4]", 289}, {"p_delta[5]", 281},
    {"p_delta[6]", 294}, {"p_delta[7]", 295}, {"p_delta[8]", 296},
    {"p_delta[9]", 297}, {"p_generate", 256},
};

struct ResourceContext {
  std::unordered_map<uint32_t, std::vector<uint8_t>> blobs;
};

int collectResource(void *opaque, const peparse::resource &resource) {
  auto *context = static_cast<ResourceContext *>(opaque);
  if (resource.type != peparse::RT_RCDATA || resource.buf == nullptr ||
      resource.buf->bufLen <= 0)
    return 0;
  auto &blob = context->blobs[resource.name];
  blob.assign(resource.buf->buf, resource.buf->buf + resource.buf->bufLen);
  return 0;
}

bool ensureDirectory(const std::string &path) {
  return mkdir(path.c_str(), 0700) == 0 || errno == EEXIST;
}

bool writeFile(const std::string &path, const std::vector<uint8_t> &bytes) {
  std::ofstream output(path, std::ios::binary | std::ios::trunc);
  if (!output)
    return false;
  output.write(reinterpret_cast<const char *>(bytes.data()),
               static_cast<std::streamsize>(bytes.size()));
  return output.good();
}

std::vector<uint8_t> readFile(const std::string &path) {
  std::ifstream input(path, std::ios::binary | std::ios::ate);
  if (!input)
    return {};
  const std::streamsize size = input.tellg();
  if (size < 20)
    return {};
  input.seekg(0, std::ios::beg);
  std::vector<uint8_t> bytes(static_cast<size_t>(size));
  input.read(reinterpret_cast<char *>(bytes.data()), size);
  return input.good() ? bytes : std::vector<uint8_t>{};
}

// Lossless.dll stores descriptor bindings using HLSL register numbers. The
// Vulkan backend builds dense, type-grouped descriptor layouts, so rewrite
// the decorations without altering any shader instructions.
bool rewriteBindings(std::vector<uint8_t> &spirv) {
  if (spirv.size() < 20 || spirv.size() % sizeof(uint32_t) != 0)
    return false;
  auto *words = reinterpret_cast<uint32_t *>(spirv.data());
  const size_t wordCount = spirv.size() / sizeof(uint32_t);
  if (words[0] != kSpirvMagic)
    return false;

  enum Kind { UNIFORM = 0, SAMPLER = 1, SAMPLED = 2, STORAGE = 3, UNKNOWN = 4 };
  struct Site {
    size_t word;
    uint32_t variable;
    uint32_t original;
    Kind kind = UNKNOWN;
  };
  std::unordered_map<uint32_t, Kind> types;
  std::unordered_map<uint32_t, uint32_t> pointees;
  std::unordered_map<uint32_t, uint32_t> variables;
  std::vector<Site> sites;

  for (size_t i = 5; i < wordCount;) {
    const uint32_t instruction = words[i];
    const uint32_t count = instruction >> 16;
    const uint32_t opcode = instruction & 0xffffu;
    if (count == 0 || i + count > wordCount)
      return false;
    if (opcode == 54) // OpFunction
      break;
    if (opcode == 26 && count >= 2) // OpTypeSampler
      types[words[i + 1]] = SAMPLER;
    else if (opcode == 25 && count >= 8) // OpTypeImage
      types[words[i + 1]] = words[i + 7] == 2 ? STORAGE : SAMPLED;
    else if (opcode == 27 && count >= 2) // OpTypeSampledImage
      types[words[i + 1]] = SAMPLED;
    else if (opcode == 30 && count >= 2) // OpTypeStruct (constant buffer)
      types[words[i + 1]] = UNIFORM;
    else if (opcode == 32 && count == 4) // OpTypePointer
      pointees[words[i + 1]] = words[i + 3];
    else if (opcode == 59 && count >= 4) // OpVariable
      variables[words[i + 2]] = words[i + 1];
    else if (opcode == 71 && count == 4 && words[i + 2] == 33) // Binding
      sites.push_back({i + 3, words[i + 1], words[i + 3]});
    i += count;
  }

  for (auto &site : sites) {
    auto variable = variables.find(site.variable);
    if (variable == variables.end())
      return false;
    auto pointee = pointees.find(variable->second);
    if (pointee == pointees.end())
      return false;
    auto type = types.find(pointee->second);
    if (type == types.end())
      return false;
    site.kind = type->second;
  }
  std::stable_sort(sites.begin(), sites.end(), [](const Site &a, const Site &b) {
    return a.kind != b.kind ? a.kind < b.kind : a.original < b.original;
  });
  for (size_t i = 0; i < sites.size(); ++i)
    words[sites[i].word] = static_cast<uint32_t>(i);
  return true;
}

std::string shaderPath(const std::string &root, bool fp16, uint32_t baseId) {
  char path[640];
  const uint32_t id = baseId + (fp16 ? kFp16Offset : kFp32Offset);
  std::snprintf(path, sizeof(path), "%s/%s/%u.spv", root.c_str(),
                fp16 ? "fp16" : "fp32", id);
  return path;
}

} // namespace

namespace moonlight::lsfg {

int extractShaders(const std::string &dllPath, const std::string &shaderDir) {
  peparse::parsed_pe *dll = peparse::ParsePEFromFile(dllPath.c_str());
  if (!dll)
    return EXTRACT_DLL_UNREADABLE;
  ResourceContext context;
  peparse::IterRsrc(dll, collectResource, &context);
  peparse::DestructParsedPE(dll);

  if (!ensureDirectory(shaderDir) || !ensureDirectory(shaderDir + "/fp16") ||
      !ensureDirectory(shaderDir + "/fp32"))
    return EXTRACT_WRITE_FAILED;

  unsigned fp16Count = 0;
  unsigned fp32Count = 0;
  for (uint32_t baseId : kBaseResourceIds) {
    for (bool fp16 : {true, false}) {
      const uint32_t resourceId =
          baseId + (fp16 ? kFp16Offset : kFp32Offset);
      auto found = context.blobs.find(resourceId);
      if (found == context.blobs.end())
        continue;
      std::vector<uint8_t> shader = found->second;
      if (!rewriteBindings(shader))
        continue;
      // Android Vulkan 1.1 implementations accept SPIR-V through version 1.3.
      auto *words = reinterpret_cast<uint32_t *>(shader.data());
      if (words[1] > 0x00010300u)
        words[1] = 0x00010300u;
      if (!writeFile(shaderPath(shaderDir, fp16, baseId), shader))
        return EXTRACT_WRITE_FAILED;
      fp16 ? ++fp16Count : ++fp32Count;
    }
  }

  LSFG_LOGI("Imported Lossless Scaling shaders: FP16=%u FP32=%u",
            fp16Count, fp32Count);
  return fp16Count == kBaseResourceIds.size() ||
                 fp32Count == kBaseResourceIds.size()
             ? EXTRACT_OK
             : EXTRACT_SHADER_SET_INCOMPLETE;
}

bool hasCompleteShaderSet(const std::string &shaderDir, bool fp16) {
  for (uint32_t id : kBaseResourceIds) {
    struct stat info {};
    if (stat(shaderPath(shaderDir, fp16, id).c_str(), &info) != 0 ||
        info.st_size < 20)
      return false;
  }
  return true;
}

FrameGenerator::~FrameGenerator() { destroy(); }

uint32_t FrameGenerator::toAhbFormat(VkFormat format) {
  switch (format) {
  case VK_FORMAT_R8G8B8A8_UNORM:
  case VK_FORMAT_R8G8B8A8_SRGB:
    return AHARDWAREBUFFER_FORMAT_R8G8B8A8_UNORM;
  case VK_FORMAT_R16G16B16A16_SFLOAT:
    return AHARDWAREBUFFER_FORMAT_R16G16B16A16_FLOAT;
  case VK_FORMAT_A2B10G10R10_UNORM_PACK32:
    return AHARDWAREBUFFER_FORMAT_R10G10B10A2_UNORM;
  default:
    return 0;
  }
}

bool FrameGenerator::allocateBuffers(uint32_t width, uint32_t height,
                                     VkFormat format) {
  const uint32_t ahbFormat = toAhbFormat(format);
  if (ahbFormat == 0) {
    lastError_ = "The selected Vulkan surface format cannot be shared with LSFG";
    return false;
  }
  AHardwareBuffer_Desc description{};
  description.width = width;
  description.height = height;
  description.layers = 1;
  description.format = ahbFormat;
  description.usage = AHARDWAREBUFFER_USAGE_GPU_SAMPLED_IMAGE |
                      AHARDWAREBUFFER_USAGE_GPU_COLOR_OUTPUT;
  if (!loadAhbFunctions()) {
    lastError_ = "LSFG requires Android 8.0 or newer";
    return false;
  }
  for (AHardwareBuffer **buffer : {&inputs_[0], &inputs_[1], &output_}) {
    if (allocateAhb(&description, buffer) != 0 || *buffer == nullptr) {
      lastError_ = "Unable to allocate LSFG hardware buffers";
      return false;
    }
  }
  return true;
}

bool FrameGenerator::initialize(uint32_t width, uint32_t height, VkFormat format,
                                bool hdr, uint64_t deviceId,
                                float internalFlowScale,
                                float publicFlowScale, bool performanceMode,
                                const std::string &shaderDir) {
  destroy();
  if (!allocateBuffers(width, height, format)) {
    destroy();
    return false;
  }

  const bool useFp16 = hasCompleteShaderSet(shaderDir, true);
  const bool useFp32 = hasCompleteShaderSet(shaderDir, false);
  if (!useFp16 && !useFp32) {
    lastError_ = "Lossless Scaling shaders have not been imported";
    destroy();
    return false;
  }
  auto loader = [shaderDir, useFp16](const std::string &name) {
    auto found = kShaderIds.find(name);
    if (found == kShaderIds.end())
      return std::vector<uint8_t>{};
    return readFile(shaderPath(shaderDir, useFp16, found->second));
  };

  try {
    // x2 means one generated frame between each pair of decoded frames.
    performanceMode_ = performanceMode;
    if (performanceMode_) {
      LSFG_3_1P::initialize(deviceId, hdr, internalFlowScale, 1, loader);
    } else {
      LSFG_3_1::initialize(deviceId, hdr, internalFlowScale, 1, loader);
    }
    libraryInitialized_ = true;
    std::vector<AHardwareBuffer *> outputs{output_};
    if (performanceMode_) {
      contextId_ = LSFG_3_1P::createContextFromAHB(
          inputs_[0], inputs_[1], outputs, {width, height}, format);
    } else {
      contextId_ = LSFG_3_1::createContextFromAHB(
          inputs_[0], inputs_[1], outputs, {width, height}, format);
    }
    LSFG_LOGI("Initialized LSFG %s x2: %ux%u format=%d HDR=%d "
              "flow=%.2f internal=%.2f %s",
              performanceMode_ ? "3.1P Performance" : "3.1 Quality", width,
              height, format, hdr, publicFlowScale, internalFlowScale,
              useFp16 ? "FP16 shaders" : "FP32 shaders");
    return true;
  } catch (const std::exception &error) {
    lastError_ = error.what();
  } catch (...) {
    lastError_ = "Unknown LSFG initialization error";
  }
  LSFG_LOGE("LSFG initialization failed: %s", lastError_.c_str());
  destroy();
  return false;
}

bool FrameGenerator::generate() {
  if (contextId_ < 0)
    return false;
  try {
    if (performanceMode_) {
      LSFG_3_1P::presentContext(contextId_, -1, {});
      LSFG_3_1P::waitIdle();
    } else {
      LSFG_3_1::presentContext(contextId_, -1, {});
      LSFG_3_1::waitIdle();
    }
    return true;
  } catch (const std::exception &error) {
    lastError_ = error.what();
  } catch (...) {
    lastError_ = "Unknown LSFG dispatch error";
  }
  LSFG_LOGE("LSFG dispatch failed: %s", lastError_.c_str());
  return false;
}

AHardwareBuffer *FrameGenerator::input(unsigned index) const {
  return index < 2 ? inputs_[index] : nullptr;
}

void FrameGenerator::destroy() {
  if (contextId_ >= 0) {
    if (performanceMode_)
      LSFG_3_1P::deleteContext(contextId_);
    else
      LSFG_3_1::deleteContext(contextId_);
    contextId_ = -1;
  }
  if (libraryInitialized_) {
    if (performanceMode_)
      LSFG_3_1P::finalize();
    else
      LSFG_3_1::finalize();
    libraryInitialized_ = false;
  }
  for (AHardwareBuffer *&input : inputs_) {
    if (input && releaseAhb)
      releaseAhb(input);
    input = nullptr;
  }
  if (output_ && releaseAhb)
    releaseAhb(output_);
  output_ = nullptr;
}

} // namespace moonlight::lsfg
