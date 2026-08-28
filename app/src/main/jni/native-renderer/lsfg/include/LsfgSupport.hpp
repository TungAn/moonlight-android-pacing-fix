#pragma once

#include <android/hardware_buffer.h>
#include <vulkan/vulkan_core.h>

#include <cstdint>
#include <string>

namespace moonlight::lsfg {

enum ExtractResult : int {
  EXTRACT_OK = 0,
  EXTRACT_DLL_UNREADABLE = -1,
  EXTRACT_SHADER_SET_INCOMPLETE = -2,
  EXTRACT_WRITE_FAILED = -3,
};

// Extracts only the precompiled SPIR-V resources from the user's licensed
// Lossless.dll. The DLL is never retained or shipped by Moonlight.
int extractShaders(const std::string &dllPath, const std::string &shaderDir);
bool hasCompleteShaderSet(const std::string &shaderDir, bool fp16);

class FrameGenerator {
public:
  FrameGenerator() = default;
  ~FrameGenerator();

  FrameGenerator(const FrameGenerator &) = delete;
  FrameGenerator &operator=(const FrameGenerator &) = delete;

  bool initialize(uint32_t width, uint32_t height, VkFormat format,
                  bool hdr, uint64_t deviceId, float internalFlowScale,
                  float publicFlowScale, bool performanceMode,
                  const std::string &shaderDir);
  bool generate();
  void destroy();

  bool ready() const { return contextId_ >= 0; }
  AHardwareBuffer *input(unsigned index) const;
  AHardwareBuffer *output() const { return output_; }
  const std::string &lastError() const { return lastError_; }

private:
  bool allocateBuffers(uint32_t width, uint32_t height, VkFormat format);
  static uint32_t toAhbFormat(VkFormat format);

  AHardwareBuffer *inputs_[2]{};
  AHardwareBuffer *output_ = nullptr;
  int32_t contextId_ = -1;
  bool libraryInitialized_ = false;
  bool performanceMode_ = true;
  std::string lastError_;
};

} // namespace moonlight::lsfg
