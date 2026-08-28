#ifndef VK_USE_PLATFORM_ANDROID_KHR
#define VK_USE_PLATFORM_ANDROID_KHR
#endif

#ifndef VK_NO_PROTOTYPES
#define VK_NO_PROTOTYPES 1
#endif

#include <vulkan/vulkan.h>
#include <vulkan/vulkan_android.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstddef>
#include <cstring>
#include <jni.h>
#include <list>
#include <mutex>
#include <optional>
#include <set>
#include <string>
#include <unordered_map>
#include <vector>

#include <sys/stat.h>

#include <android/hardware_buffer.h>
#include <android/log.h>
#include <android/native_window.h>
#include <android/native_window_jni.h>
#include <android/performance_hint.h>
#include <dlfcn.h>
#include <media/NdkImage.h>
#include <media/NdkImageReader.h>
#include <fcntl.h>
#include <poll.h>
#include <sys/resource.h>
#include <sys/syscall.h>
#include <time.h>
#include <unistd.h>

#define LOGI(...)                                                              \
  __android_log_print(ANDROID_LOG_INFO, "NativeVulkanRenderer", __VA_ARGS__)
#define LOGE(...)                                                              \
  __android_log_print(ANDROID_LOG_ERROR, "NativeVulkanRenderer", __VA_ARGS__)
#define LOGW(...)                                                              \
  __android_log_print(ANDROID_LOG_WARN, "NativeVulkanRenderer", __VA_ARGS__)

// Vulkan Function Pointers
#define VK_GLOBAL_FUNC(name) static PFN_##name name = nullptr;
#define VK_INSTANCE_FUNC(name) static PFN_##name name = nullptr;
#define VK_DEVICE_FUNC(name) static PFN_##name name = nullptr;

VK_GLOBAL_FUNC(vkGetInstanceProcAddr)
VK_GLOBAL_FUNC(vkCreateInstance)
VK_GLOBAL_FUNC(vkEnumerateInstanceExtensionProperties)

VK_INSTANCE_FUNC(vkCreateDevice)
VK_INSTANCE_FUNC(vkGetDeviceProcAddr)
VK_INSTANCE_FUNC(vkEnumeratePhysicalDevices)
VK_INSTANCE_FUNC(vkGetPhysicalDeviceProperties)
VK_INSTANCE_FUNC(vkGetPhysicalDeviceQueueFamilyProperties)
VK_INSTANCE_FUNC(vkGetPhysicalDeviceMemoryProperties)
VK_INSTANCE_FUNC(vkGetPhysicalDeviceFormatProperties)
VK_INSTANCE_FUNC(vkCreateAndroidSurfaceKHR)
VK_INSTANCE_FUNC(vkDestroySurfaceKHR)
VK_INSTANCE_FUNC(vkGetPhysicalDeviceSurfaceSupportKHR)
VK_INSTANCE_FUNC(vkGetPhysicalDeviceSurfaceFormatsKHR)
VK_INSTANCE_FUNC(vkGetPhysicalDeviceSurfacePresentModesKHR)
VK_INSTANCE_FUNC(vkGetPhysicalDeviceSurfaceCapabilitiesKHR)
VK_INSTANCE_FUNC(vkEnumerateDeviceExtensionProperties)
VK_INSTANCE_FUNC(vkDestroyInstance)

VK_DEVICE_FUNC(vkGetDeviceQueue)
VK_DEVICE_FUNC(vkCreateSwapchainKHR)
VK_DEVICE_FUNC(vkDestroySwapchainKHR)
VK_DEVICE_FUNC(vkGetSwapchainImagesKHR)
VK_DEVICE_FUNC(vkAcquireNextImageKHR)
VK_DEVICE_FUNC(vkQueuePresentKHR)
VK_DEVICE_FUNC(vkCreateImageView)
VK_DEVICE_FUNC(vkDestroyImageView)
VK_DEVICE_FUNC(vkCreateRenderPass)
VK_DEVICE_FUNC(vkDestroyRenderPass)
VK_DEVICE_FUNC(vkCreatePipelineLayout)
VK_DEVICE_FUNC(vkDestroyPipelineLayout)
VK_DEVICE_FUNC(vkCreateGraphicsPipelines)
VK_DEVICE_FUNC(vkDestroyPipeline)
VK_DEVICE_FUNC(vkCreateFramebuffer)
VK_DEVICE_FUNC(vkDestroyFramebuffer)
VK_DEVICE_FUNC(vkCreateCommandPool)
VK_DEVICE_FUNC(vkDestroyCommandPool)
VK_DEVICE_FUNC(vkAllocateCommandBuffers)
VK_DEVICE_FUNC(vkFreeCommandBuffers)
VK_DEVICE_FUNC(vkBeginCommandBuffer)
VK_DEVICE_FUNC(vkEndCommandBuffer)
VK_DEVICE_FUNC(vkResetCommandBuffer)
VK_DEVICE_FUNC(vkCmdBeginRenderPass)
VK_DEVICE_FUNC(vkCmdEndRenderPass)
VK_DEVICE_FUNC(vkCmdBindPipeline)
VK_DEVICE_FUNC(vkCmdPushConstants)
VK_DEVICE_FUNC(vkCmdDraw)
VK_DEVICE_FUNC(vkQueueSubmit)
VK_DEVICE_FUNC(vkQueueWaitIdle)
VK_DEVICE_FUNC(vkGetFenceStatus)
VK_DEVICE_FUNC(vkWaitForFences)
VK_DEVICE_FUNC(vkResetFences)
VK_DEVICE_FUNC(vkCreateSemaphore)
VK_DEVICE_FUNC(vkDestroySemaphore)
VK_DEVICE_FUNC(vkCreateFence)
VK_DEVICE_FUNC(vkDestroyFence)
VK_DEVICE_FUNC(vkDeviceWaitIdle)
VK_DEVICE_FUNC(vkDestroyDevice)
VK_DEVICE_FUNC(vkGetAndroidHardwareBufferPropertiesANDROID)
VK_DEVICE_FUNC(vkCreateImage)
VK_DEVICE_FUNC(vkDestroyImage)
VK_DEVICE_FUNC(vkAllocateMemory)
VK_DEVICE_FUNC(vkFreeMemory)
VK_DEVICE_FUNC(vkBindImageMemory)
VK_DEVICE_FUNC(vkGetImageMemoryRequirements)
VK_DEVICE_FUNC(vkCreateBuffer)
VK_DEVICE_FUNC(vkDestroyBuffer)
VK_DEVICE_FUNC(vkGetBufferMemoryRequirements)
VK_DEVICE_FUNC(vkBindBufferMemory)
VK_DEVICE_FUNC(vkMapMemory)
VK_DEVICE_FUNC(vkUnmapMemory)
VK_DEVICE_FUNC(vkFlushMappedMemoryRanges)
VK_DEVICE_FUNC(vkCreateShaderModule)
VK_DEVICE_FUNC(vkDestroyShaderModule)
VK_DEVICE_FUNC(vkCreateDescriptorSetLayout)
VK_DEVICE_FUNC(vkDestroyDescriptorSetLayout)
VK_DEVICE_FUNC(vkCreateDescriptorPool)
VK_DEVICE_FUNC(vkDestroyDescriptorPool)
VK_DEVICE_FUNC(vkAllocateDescriptorSets)
VK_DEVICE_FUNC(vkUpdateDescriptorSets)
VK_DEVICE_FUNC(vkCmdBindDescriptorSets)
VK_DEVICE_FUNC(vkCreateSampler)
VK_DEVICE_FUNC(vkDestroySampler)
VK_DEVICE_FUNC(vkBindImageMemory2KHR)
VK_DEVICE_FUNC(vkCreateSamplerYcbcrConversionKHR)
VK_DEVICE_FUNC(vkDestroySamplerYcbcrConversionKHR)
VK_DEVICE_FUNC(vkCmdPipelineBarrier)
VK_DEVICE_FUNC(vkCmdPipelineBarrier2KHR)
VK_DEVICE_FUNC(vkCmdCopyBufferToImage)
VK_DEVICE_FUNC(vkCmdBlitImage)
VK_DEVICE_FUNC(vkSetHdrMetadataEXT)
VK_DEVICE_FUNC(vkCreatePipelineCache)
VK_DEVICE_FUNC(vkDestroyPipelineCache)
VK_DEVICE_FUNC(vkGetPipelineCacheData)
VK_DEVICE_FUNC(vkGetSwapchainStatusKHR)
VK_DEVICE_FUNC(vkImportSemaphoreFdKHR)

static void *s_libvulkan = nullptr;

static bool initVulkanLoader() {
  if (s_libvulkan)
    return true;
  s_libvulkan = dlopen("libvulkan.so", RTLD_NOW);
  if (!s_libvulkan) {
    LOGE("Failed to load libvulkan.so");
    return false;
  }

  vkGetInstanceProcAddr =
      (PFN_vkGetInstanceProcAddr)dlsym(s_libvulkan, "vkGetInstanceProcAddr");
  if (!vkGetInstanceProcAddr)
    return false;

#define LOAD_GLOBAL(name)                                                      \
  name = (PFN_##name)vkGetInstanceProcAddr(nullptr, #name);
  LOAD_GLOBAL(vkCreateInstance)
  LOAD_GLOBAL(vkEnumerateInstanceExtensionProperties)
  return vkCreateInstance != nullptr;
}

static void loadInstanceFuncs(VkInstance instance) {
#define LOAD_INSTANCE(name)                                                    \
  name = (PFN_##name)vkGetInstanceProcAddr(instance, #name);
  LOAD_INSTANCE(vkCreateDevice)
  LOAD_INSTANCE(vkGetDeviceProcAddr)
  LOAD_INSTANCE(vkEnumeratePhysicalDevices)
  LOAD_INSTANCE(vkGetPhysicalDeviceProperties)
  LOAD_INSTANCE(vkGetPhysicalDeviceQueueFamilyProperties)
  LOAD_INSTANCE(vkGetPhysicalDeviceMemoryProperties)
  LOAD_INSTANCE(vkGetPhysicalDeviceFormatProperties)
  LOAD_INSTANCE(vkCreateAndroidSurfaceKHR)
  LOAD_INSTANCE(vkDestroySurfaceKHR)
  LOAD_INSTANCE(vkGetPhysicalDeviceSurfaceSupportKHR)
  LOAD_INSTANCE(vkGetPhysicalDeviceSurfaceFormatsKHR)
  LOAD_INSTANCE(vkGetPhysicalDeviceSurfacePresentModesKHR)
  LOAD_INSTANCE(vkGetPhysicalDeviceSurfaceCapabilitiesKHR)
  LOAD_INSTANCE(vkEnumerateDeviceExtensionProperties)
  LOAD_INSTANCE(vkDestroyInstance)
}

static void loadDeviceFuncs(VkDevice device) {
#define LOAD_DEVICE(name) name = (PFN_##name)vkGetDeviceProcAddr(device, #name);
  LOAD_DEVICE(vkGetDeviceQueue)
  LOAD_DEVICE(vkCreateSwapchainKHR)
  LOAD_DEVICE(vkDestroySwapchainKHR)
  LOAD_DEVICE(vkGetSwapchainImagesKHR)
  LOAD_DEVICE(vkAcquireNextImageKHR)
  LOAD_DEVICE(vkQueuePresentKHR)
  LOAD_DEVICE(vkCreateImageView)
  LOAD_DEVICE(vkDestroyImageView)
  LOAD_DEVICE(vkCreateRenderPass)
  LOAD_DEVICE(vkDestroyRenderPass)
  LOAD_DEVICE(vkCreatePipelineLayout)
  LOAD_DEVICE(vkDestroyPipelineLayout)
  LOAD_DEVICE(vkCreateGraphicsPipelines)
  LOAD_DEVICE(vkDestroyPipeline)
  LOAD_DEVICE(vkCreateFramebuffer)
  LOAD_DEVICE(vkDestroyFramebuffer)
  LOAD_DEVICE(vkCreateCommandPool)
  LOAD_DEVICE(vkDestroyCommandPool)
  LOAD_DEVICE(vkAllocateCommandBuffers)
  LOAD_DEVICE(vkFreeCommandBuffers)
  LOAD_DEVICE(vkBeginCommandBuffer)
  LOAD_DEVICE(vkEndCommandBuffer)
  LOAD_DEVICE(vkResetCommandBuffer)
  LOAD_DEVICE(vkCmdBeginRenderPass)
  LOAD_DEVICE(vkCmdEndRenderPass)
  LOAD_DEVICE(vkCmdBindPipeline)
  LOAD_DEVICE(vkCmdPushConstants)
  LOAD_DEVICE(vkCmdDraw)
  LOAD_DEVICE(vkQueueSubmit)
  LOAD_DEVICE(vkQueueWaitIdle)
  LOAD_DEVICE(vkGetFenceStatus)
  LOAD_DEVICE(vkWaitForFences)
  LOAD_DEVICE(vkResetFences)
  LOAD_DEVICE(vkCreateSemaphore)
  LOAD_DEVICE(vkDestroySemaphore)
  LOAD_DEVICE(vkCreateFence)
  LOAD_DEVICE(vkDestroyFence)
  LOAD_DEVICE(vkDeviceWaitIdle)
  LOAD_DEVICE(vkDestroyDevice)
  LOAD_DEVICE(vkGetAndroidHardwareBufferPropertiesANDROID)
  LOAD_DEVICE(vkCreateImage)
  LOAD_DEVICE(vkDestroyImage)
  LOAD_DEVICE(vkAllocateMemory)
  LOAD_DEVICE(vkFreeMemory)
  LOAD_DEVICE(vkBindImageMemory)
  LOAD_DEVICE(vkGetImageMemoryRequirements)
  LOAD_DEVICE(vkCreateBuffer)
  LOAD_DEVICE(vkDestroyBuffer)
  LOAD_DEVICE(vkGetBufferMemoryRequirements)
  LOAD_DEVICE(vkBindBufferMemory)
  LOAD_DEVICE(vkMapMemory)
  LOAD_DEVICE(vkUnmapMemory)
  LOAD_DEVICE(vkFlushMappedMemoryRanges)
  LOAD_DEVICE(vkCreateShaderModule)
  LOAD_DEVICE(vkDestroyShaderModule)
  LOAD_DEVICE(vkCreateDescriptorSetLayout)
  LOAD_DEVICE(vkDestroyDescriptorSetLayout)
  LOAD_DEVICE(vkCreateDescriptorPool)
  LOAD_DEVICE(vkDestroyDescriptorPool)
  LOAD_DEVICE(vkAllocateDescriptorSets)
  LOAD_DEVICE(vkUpdateDescriptorSets)
  LOAD_DEVICE(vkCmdBindDescriptorSets)
  LOAD_DEVICE(vkCreateSampler)
  LOAD_DEVICE(vkDestroySampler)
  LOAD_DEVICE(vkBindImageMemory2KHR)
  LOAD_DEVICE(vkCreateSamplerYcbcrConversionKHR)
  LOAD_DEVICE(vkDestroySamplerYcbcrConversionKHR)
  LOAD_DEVICE(vkCmdPipelineBarrier)
  LOAD_DEVICE(vkCmdPipelineBarrier2KHR)
  LOAD_DEVICE(vkCmdCopyBufferToImage)
  LOAD_DEVICE(vkCmdBlitImage)
  LOAD_DEVICE(vkSetHdrMetadataEXT)
  LOAD_DEVICE(vkCreatePipelineCache)
  LOAD_DEVICE(vkDestroyPipelineCache)
  LOAD_DEVICE(vkGetPipelineCacheData)
  LOAD_DEVICE(vkGetSwapchainStatusKHR)
  LOAD_DEVICE(vkImportSemaphoreFdKHR)
}

typedef void (*PFN_AHardwareBuffer_describe)(const AHardwareBuffer *,
                                             AHardwareBuffer_Desc *);
static PFN_AHardwareBuffer_describe s_describe = nullptr;

typedef void (*PFN_AHardwareBuffer_acquire)(AHardwareBuffer *);
static PFN_AHardwareBuffer_acquire s_acquireHardwareBuffer = nullptr;

typedef void (*PFN_AHardwareBuffer_release)(AHardwareBuffer *);
static PFN_AHardwareBuffer_release s_releaseHardwareBuffer = nullptr;

typedef int32_t (*PFN_ANativeWindow_setBuffersDataSpace)(ANativeWindow *,
                                                         int32_t);
static PFN_ANativeWindow_setBuffersDataSpace s_setBuffersDataSpace = nullptr;

typedef jobject (*PFN_ANativeWindow_toSurface)(JNIEnv *, ANativeWindow *);
static PFN_ANativeWindow_toSurface s_nativeWindowToSurface = nullptr;

typedef media_status_t (*PFN_AImageReader_newWithUsage)(
    int32_t, int32_t, int32_t, uint64_t, int32_t, AImageReader **);
typedef media_status_t (*PFN_AImageReader_setImageListener)(
    AImageReader *, AImageReader_ImageListener *);
typedef media_status_t (*PFN_AImageReader_getWindow)(
    AImageReader *, ANativeWindow **);
typedef media_status_t (*PFN_AImageReader_acquireLatestImageAsync)(
    AImageReader *, AImage **, int *);
typedef media_status_t (*PFN_AImage_getHardwareBuffer)(
    const AImage *, AHardwareBuffer **);
typedef media_status_t (*PFN_AImage_getTimestamp)(const AImage *, int64_t *);
typedef void (*PFN_AImage_delete)(AImage *);
typedef void (*PFN_AImageReader_delete)(AImageReader *);

static PFN_AImageReader_newWithUsage s_imageReaderNewWithUsage = nullptr;
static PFN_AImageReader_setImageListener s_imageReaderSetImageListener =
    nullptr;
static PFN_AImageReader_getWindow s_imageReaderGetWindow = nullptr;
static PFN_AImageReader_acquireLatestImageAsync
    s_imageReaderAcquireLatestImageAsync = nullptr;
static PFN_AImage_getHardwareBuffer s_imageGetHardwareBuffer = nullptr;
static PFN_AImage_getTimestamp s_imageGetTimestamp = nullptr;
static PFN_AImage_delete s_imageDelete = nullptr;
static PFN_AImageReader_delete s_imageReaderDelete = nullptr;

typedef APerformanceHintManager *(*PFN_APerformanceHint_getManager)();
typedef APerformanceHintSession *(*PFN_APerformanceHint_createSession)(
    APerformanceHintManager *, const int32_t *, size_t, int64_t);
typedef int (*PFN_APerformanceHint_reportActualWorkDuration)(
    APerformanceHintSession *, int64_t);
typedef void (*PFN_APerformanceHint_closeSession)(APerformanceHintSession *);

static PFN_APerformanceHint_getManager s_getPerformanceHintManager = nullptr;
static PFN_APerformanceHint_createSession s_createPerformanceHintSession =
    nullptr;
static PFN_APerformanceHint_reportActualWorkDuration
    s_reportActualWorkDuration = nullptr;
static PFN_APerformanceHint_closeSession s_closePerformanceHintSession =
    nullptr;

static void *s_libandroid = nullptr;
static void *s_libmediandk = nullptr;
static void *s_libc = nullptr;

typedef uint64_t (*PFN_android_fdsan_get_owner_tag)(int);
typedef int (*PFN_android_fdsan_close_with_tag)(int, uint64_t);

static PFN_android_fdsan_get_owner_tag s_fdsanGetOwnerTag = nullptr;
static PFN_android_fdsan_close_with_tag s_fdsanCloseWithTag = nullptr;

static void initLibAndroid() {
  if (s_libandroid != nullptr)
    return;
  s_libandroid = dlopen("libandroid.so", RTLD_NOW);
  if (s_libandroid) {
    s_describe = (PFN_AHardwareBuffer_describe)dlsym(
        s_libandroid, "AHardwareBuffer_describe");
    s_acquireHardwareBuffer = (PFN_AHardwareBuffer_acquire)dlsym(
        s_libandroid, "AHardwareBuffer_acquire");
    s_releaseHardwareBuffer = (PFN_AHardwareBuffer_release)dlsym(
        s_libandroid, "AHardwareBuffer_release");
    s_setBuffersDataSpace = (PFN_ANativeWindow_setBuffersDataSpace)dlsym(
        s_libandroid, "ANativeWindow_setBuffersDataSpace");
    s_nativeWindowToSurface = (PFN_ANativeWindow_toSurface)dlsym(
        s_libandroid, "ANativeWindow_toSurface");
    s_getPerformanceHintManager =
        (PFN_APerformanceHint_getManager)dlsym(
            s_libandroid, "APerformanceHint_getManager");
    s_createPerformanceHintSession =
        (PFN_APerformanceHint_createSession)dlsym(
            s_libandroid, "APerformanceHint_createSession");
    s_reportActualWorkDuration =
        (PFN_APerformanceHint_reportActualWorkDuration)dlsym(
            s_libandroid, "APerformanceHint_reportActualWorkDuration");
    s_closePerformanceHintSession =
        (PFN_APerformanceHint_closeSession)dlsym(
            s_libandroid, "APerformanceHint_closeSession");
  }
}

static void initLibMediaNdk() {
  if (s_libmediandk)
    return;

  s_libmediandk = dlopen("libmediandk.so", RTLD_NOW);
  if (!s_libmediandk)
    return;

  s_imageReaderNewWithUsage =
      (PFN_AImageReader_newWithUsage)dlsym(
          s_libmediandk, "AImageReader_newWithUsage");
  s_imageReaderSetImageListener =
      (PFN_AImageReader_setImageListener)dlsym(
          s_libmediandk, "AImageReader_setImageListener");
  s_imageReaderGetWindow =
      (PFN_AImageReader_getWindow)dlsym(
          s_libmediandk, "AImageReader_getWindow");
  s_imageReaderAcquireLatestImageAsync =
      (PFN_AImageReader_acquireLatestImageAsync)dlsym(
          s_libmediandk, "AImageReader_acquireLatestImageAsync");
  s_imageGetHardwareBuffer =
      (PFN_AImage_getHardwareBuffer)dlsym(
          s_libmediandk, "AImage_getHardwareBuffer");
  s_imageGetTimestamp = (PFN_AImage_getTimestamp)dlsym(
      s_libmediandk, "AImage_getTimestamp");
  s_imageDelete =
      (PFN_AImage_delete)dlsym(s_libmediandk, "AImage_delete");
  s_imageReaderDelete =
      (PFN_AImageReader_delete)dlsym(
          s_libmediandk, "AImageReader_delete");
}

static void initFdSan() {
  if (s_libc)
    return;

  s_libc = dlopen("libc.so", RTLD_NOW);
  if (!s_libc)
    return;

  s_fdsanGetOwnerTag =
      (PFN_android_fdsan_get_owner_tag)dlsym(
          s_libc, "android_fdsan_get_owner_tag");
  s_fdsanCloseWithTag =
      (PFN_android_fdsan_close_with_tag)dlsym(
          s_libc, "android_fdsan_close_with_tag");
}

static void closeAcquireFenceFd(int fd) {
  if (fd < 0)
    return;

  if (s_fdsanGetOwnerTag && s_fdsanCloseWithTag) {
    s_fdsanCloseWithTag(fd, s_fdsanGetOwnerTag(fd));
  } else {
    close(fd);
  }
}

// ADATASPACE_BT2020_PQ: BT.2020 + ST2084/PQ + full RGB range. The decoder's
// YUV input is limited-range, but Vulkan samples and expands it to RGB before
// writing the swapchain. Marking that RGB swapchain as ITU limited-range is
// invalid on some Android compositors (including the Retroid Pocket 6) and
// ANativeWindow_setBuffersDataSpace() rejects it with EINVAL.
static const int32_t kDataspaceBT2020_PQ =
    (6 << 16) | (7 << 22) | (1 << 27);

// ADATASPACE_SCRGB_LINEAR: BT.709 primaries + linear transfer + extended
// range. This must be applied before creating an FP16 scRGB swapchain so
// Android doesn't retain HDR10/PQ metadata from an earlier queue dataspace.
static const int32_t kDataspaceScRgbLinear =
    (1 << 16) | (1 << 22) | (3 << 27);

// ADATASPACE_SRGB: BT.709 primaries + sRGB transfer + full range. Assign this
// explicitly for SDR swapchains so a reused Android BufferQueue cannot retain
// scRGB/PQ state from a preceding HDR renderer.
static const int32_t kDataspaceSrgb =
    (1 << 16) | (2 << 22) | (1 << 27);

static uint64_t getMonotonicTimeNs() {
  timespec ts{};
  clock_gettime(CLOCK_MONOTONIC, &ts);
  return (uint64_t)ts.tv_sec * 1000000000ULL + (uint64_t)ts.tv_nsec;
}

struct HdrColor3 {
  double r;
  double g;
  double b;
};

static double hdrPqToNits(double pq) {
  constexpr double c1 = 0.8359375;
  constexpr double c2 = 18.8515625;
  constexpr double c3 = 18.6875;
  constexpr double m1 = 0.1593017578125;
  constexpr double m2 = 78.84375;
  pq = std::max(0.0, std::min(pq, 1.0));
  double p = std::pow(pq, 1.0 / m2);
  double numerator = std::max(p - c1, 0.0);
  double denominator = std::max(c2 - c3 * p, 1e-12);
  return 10000.0 * std::pow(numerator / denominator, 1.0 / m1);
}

static double hdrNitsToPq(double nits) {
  constexpr double c1 = 0.8359375;
  constexpr double c2 = 18.8515625;
  constexpr double c3 = 18.6875;
  constexpr double m1 = 0.1593017578125;
  constexpr double m2 = 78.84375;
  double normalized = std::pow(
      std::max(0.0, std::min(nits, 10000.0)) / 10000.0, m1);
  return std::pow((c1 + c2 * normalized) / (1.0 + c3 * normalized), m2);
}

static HdrColor3 hdrPqRgbToICtCp(HdrColor3 pqRgb) {
  HdrColor3 rgbNits = {hdrPqToNits(pqRgb.r), hdrPqToNits(pqRgb.g),
                       hdrPqToNits(pqRgb.b)};
  HdrColor3 lmsNits = {
      0.412109375 * rgbNits.r + 0.52392578125 * rgbNits.g +
          0.06396484375 * rgbNits.b,
      0.166748046875 * rgbNits.r + 0.720458984375 * rgbNits.g +
          0.11279296875 * rgbNits.b,
      0.024169921875 * rgbNits.r + 0.075439453125 * rgbNits.g +
          0.900390625 * rgbNits.b,
  };
  HdrColor3 lmsPq = {hdrNitsToPq(lmsNits.r), hdrNitsToPq(lmsNits.g),
                     hdrNitsToPq(lmsNits.b)};
  return {
      0.5 * lmsPq.r + 0.5 * lmsPq.g,
      1.61376953125 * lmsPq.r - 3.323486328125 * lmsPq.g +
          1.709716796875 * lmsPq.b,
      4.378173828125 * lmsPq.r - 4.24560546875 * lmsPq.g -
          0.132568359375 * lmsPq.b,
  };
}

static bool hdrICtCpToPqRgb(HdrColor3 iCtCp, double chromaScale,
                            HdrColor3 *pqRgb) {
  double ct = iCtCp.g * chromaScale;
  double cp = iCtCp.b * chromaScale;
  HdrColor3 lmsPq = {
      iCtCp.r + 0.008609037037932756 * ct + 0.11102962500302596 * cp,
      iCtCp.r - 0.008609037037932756 * ct - 0.11102962500302596 * cp,
      iCtCp.r + 0.5600313357106791 * ct - 0.32062717498731885 * cp,
  };

  bool inGamut = lmsPq.r >= -1e-7 && lmsPq.r <= 1.0000001 &&
                 lmsPq.g >= -1e-7 && lmsPq.g <= 1.0000001 &&
                 lmsPq.b >= -1e-7 && lmsPq.b <= 1.0000001;
  lmsPq.r = std::max(0.0, std::min(lmsPq.r, 1.0));
  lmsPq.g = std::max(0.0, std::min(lmsPq.g, 1.0));
  lmsPq.b = std::max(0.0, std::min(lmsPq.b, 1.0));

  HdrColor3 lmsNits = {hdrPqToNits(lmsPq.r), hdrPqToNits(lmsPq.g),
                       hdrPqToNits(lmsPq.b)};
  HdrColor3 rgbNits = {
      3.4366066943330784 * lmsNits.r - 2.50645211865627 * lmsNits.g +
          0.06984542432319148 * lmsNits.b,
      -0.7913295555989287 * lmsNits.r + 1.9836004517922907 * lmsNits.g -
          0.192270896193362 * lmsNits.b,
      -0.025949899690592672 * lmsNits.r -
          0.09891371471172644 * lmsNits.g +
          1.1248636144023192 * lmsNits.b,
  };
  inGamut = inGamut && rgbNits.r >= -0.01 && rgbNits.r <= 10000.01 &&
            rgbNits.g >= -0.01 && rgbNits.g <= 10000.01 &&
            rgbNits.b >= -0.01 && rgbNits.b <= 10000.01;
  rgbNits.r = std::max(0.0, std::min(rgbNits.r, 10000.0));
  rgbNits.g = std::max(0.0, std::min(rgbNits.g, 10000.0));
  rgbNits.b = std::max(0.0, std::min(rgbNits.b, 10000.0));

  if (pqRgb) {
    *pqRgb = {hdrNitsToPq(rgbNits.r), hdrNitsToPq(rgbNits.g),
              hdrNitsToPq(rgbNits.b)};
  }
  return inGamut;
}

static HdrColor3 hdrApplyColorTuning(HdrColor3 pqRgb, double saturation,
                                     double vibrance) {
  if (std::fabs(saturation - 1.0) < 1e-7 && std::fabs(vibrance) < 1e-7)
    return pqRgb;

  HdrColor3 iCtCp = hdrPqRgbToICtCp(pqRgb);
  double chroma = std::sqrt(iCtCp.g * iCtCp.g + iCtCp.b * iCtCp.b);
  if (chroma < 1e-10)
    return pqRgb;

  double normalizedChroma = std::max(0.0, std::min(chroma * 2.0, 1.0));
  double vibranceScale =
      std::max(0.0, 1.0 + vibrance * (1.0 - normalizedChroma));
  double requestedScale =
      std::max(0.0, std::min(saturation * vibranceScale, 4.0));
  double appliedScale = requestedScale;

  if (requestedScale > 1.0 &&
      !hdrICtCpToPqRgb(iCtCp, requestedScale, nullptr)) {
    double low = 1.0;
    double high = requestedScale;
    for (int i = 0; i < 14; i++) {
      double mid = (low + high) * 0.5;
      if (hdrICtCpToPqRgb(iCtCp, mid, nullptr))
        low = mid;
      else
        high = mid;
    }
    appliedScale = low <= 1.001 ? 1.0 : 1.0 + 0.98 * (low - 1.0);
  }

  HdrColor3 output{};
  if (!hdrICtCpToPqRgb(iCtCp, appliedScale, &output)) {
    double fallbackScale = std::max(0.0, std::min(appliedScale, 1.0));
    if (!hdrICtCpToPqRgb(iCtCp, fallbackScale, &output))
      return pqRgb;
  }
  return output;
}

static uint16_t floatToHalf(float value) {
  uint32_t bits;
  std::memcpy(&bits, &value, sizeof(bits));
  uint32_t sign = (bits >> 16) & 0x8000u;
  int32_t exponent = (int32_t)((bits >> 23) & 0xffu) - 127 + 15;
  uint32_t mantissa = bits & 0x7fffffu;

  if (exponent <= 0) {
    if (exponent < -10)
      return (uint16_t)sign;
    mantissa = (mantissa | 0x800000u) >> (1 - exponent);
    return (uint16_t)(sign | ((mantissa + 0x1000u) >> 13));
  }
  if (exponent >= 31)
    return (uint16_t)(sign | 0x7c00u);

  uint32_t roundedMantissa = (mantissa + 0x1000u) >> 13;
  if (roundedMantissa == 0x400u) {
    roundedMantissa = 0;
    exponent++;
    if (exponent >= 31)
      return (uint16_t)(sign | 0x7c00u);
  }
  return (uint16_t)(sign | ((uint32_t)exponent << 10) | roundedMantissa);
}

static std::vector<float> buildHdrColorLut(uint32_t size, float saturation,
                                           float vibrance) {
  constexpr uint32_t channelCount = 4;
  std::vector<float> data((size_t)size * size * size * channelCount);
  size_t outputIndex = 0;
  double denominator = (double)(size - 1);
  for (uint32_t b = 0; b < size; b++) {
    for (uint32_t g = 0; g < size; g++) {
      for (uint32_t r = 0; r < size; r++) {
        HdrColor3 input = {(double)r / denominator, (double)g / denominator,
                           (double)b / denominator};
        HdrColor3 output =
            hdrApplyColorTuning(input, saturation, vibrance);
        data[outputIndex++] =
            (float)std::max(0.0, std::min(output.r, 1.0));
        data[outputIndex++] =
            (float)std::max(0.0, std::min(output.g, 1.0));
        data[outputIndex++] =
            (float)std::max(0.0, std::min(output.b, 1.0));
        data[outputIndex++] = 1.0f;
      }
    }
  }
  return data;
}

static constexpr int VULKAN_PACING_MAILBOX = 0;
static constexpr int VULKAN_PACING_FIFO = 1;
static constexpr int VULKAN_PACING_RAW_MAILBOX = 2;
static constexpr int VULKAN_PACING_SHARED_DEMAND = 3;
static constexpr int VULKAN_PACING_DIRECT_SURFACE = 4;
static constexpr int VULKAN_PACING_IMMEDIATE = 5;

class ScopedFd {
public:
  explicit ScopedFd(int fd) : fd(fd) {}
  ~ScopedFd() {
    if (fd >= 0)
      close(fd);
  }
  int get() const { return fd; }
  void release() { fd = -1; }

private:
  int fd;
};

#include "vulkan_shaders.h"
#include "LsfgSupport.hpp"

class VulkanRenderer {
  struct LsfgImportedImage {
    VkImage image = VK_NULL_HANDLE;
    VkDeviceMemory memory = VK_NULL_HANDLE;
    VkImageView view = VK_NULL_HANDLE;
    VkFramebuffer framebuffer = VK_NULL_HANDLE;
    AHardwareBuffer *buffer = nullptr;
  };

  struct LsfgPresentContext {
    VkCommandBuffer commandBuffer = VK_NULL_HANDLE;
    VkSemaphore imageAvailable = VK_NULL_HANDLE;
    VkFence completionFence = VK_NULL_HANDLE;
    bool inFlight = false;
  };

public:
  VulkanRenderer() {}
  ~VulkanRenderer() { destroy(); }

  static float clampFloat(float value, float minValue, float maxValue) {
    if (!std::isfinite(value))
      return minValue;
    return std::max(minValue, std::min(value, maxValue));
  }

  void init(bool hdrActive) {
    this->isHdr = hdrActive;
    initLibAndroid();
    initLibMediaNdk();
    initFdSan();
    if (!initVulkanLoader())
      return;
    createInstance();
    if (instance) {
      loadInstanceFuncs(instance);
      if (pickPhysicalDevice()) {
        createLogicalDevice();
        if (device) {
          loadDeviceFuncs(device);
          vkGetDeviceQueue(device, graphicsQueueFamilyIndex, 0, &graphicsQueue);
          loadPipelineCache();
        }
      }
    }
  }

  bool isReady() const {
    return instance != VK_NULL_HANDLE && device != VK_NULL_HANDLE &&
           graphicsQueue != VK_NULL_HANDLE;
  }

  void setCacheDir(const char *dir) {
    if (dir)
      cacheDir = dir;
  }

  void setLsfg(bool enabled, float publicFlowScale, bool performanceMode,
               int presentationMode, const char *shaderDirectory) {
    std::lock_guard<std::mutex> lock(renderMutex);
    enableLsfg = enabled;
    // Zero is the UI's safe Auto sentinel. The framegen backend expects the
    // reciprocal (resolutionInvScale), not the public LSFG flow scale.
    lsfgFlowScale = publicFlowScale > 0.0f
                        ? clampFloat(publicFlowScale, 0.25f, 2.0f)
                        : 0.5f;
    lsfgPerformanceMode = performanceMode;
    if (presentationMode == VULKAN_PACING_IMMEDIATE ||
        presentationMode == VULKAN_PACING_RAW_MAILBOX) {
      lsfgPresentationMode = presentationMode;
    } else {
      lsfgPresentationMode = VULKAN_PACING_FIFO;
    }
    lsfgShaderDir = shaderDirectory ? shaderDirectory : "";
    if (enableLsfg) {
      // Smooth mode needs FIFO so the generated and real images both reach
      // SurfaceFlinger. Experimental unbuffered mode deliberately removes
      // that guarantee in exchange for the lowest possible queue latency.
      vulkanFramePacing = lsfgPresentationMode;
    }
  }

  void setFramePacing(int framePacing) {
    std::lock_guard<std::mutex> lock(renderMutex);
    this->framePacing = framePacing;
  }

  void setVulkanFramePacing(int vulkanFramePacing) {
    std::lock_guard<std::mutex> lock(renderMutex);
    if (enableLsfg) {
      vulkanFramePacing = lsfgPresentationMode;
    }
    if (this->vulkanFramePacing != vulkanFramePacing) {
      this->vulkanFramePacing = vulkanFramePacing;
      // Force swapchain recreation to pick up new present mode
      if (swapchain != VK_NULL_HANDLE) {
        this->needsSwapchainRecreation = true;
      }
    }
  }

  void setFrameContextCount(int count) {
    std::lock_guard<std::mutex> lock(renderMutex);
    requestedFrameContextCount = std::max(1, std::min(count, 2));
  }

  void setDisplayHdrCapabilities(float maxLuminance, float minLuminance,
                                 float maxAvgLuminance) {
    std::lock_guard<std::mutex> lock(renderMutex);
    displayMaxLuminance = std::isfinite(maxLuminance) && maxLuminance > 0.0f
                              ? maxLuminance
                              : 0.0f;
    displayMinLuminance = std::isfinite(minLuminance) && minLuminance >= 0.0f
                              ? minLuminance
                              : 0.0f;
    displayMaxAvgLuminance =
        std::isfinite(maxAvgLuminance) && maxAvgLuminance > 0.0f
            ? maxAvgLuminance
            : 0.0f;
    LOGI("Display HDR caps: max=%.0f nits, min=%.4f, avg=%.0f",
         maxLuminance, minLuminance, maxAvgLuminance);
  }

  void setFsrUpscaling(bool enabled) {
    std::lock_guard<std::mutex> lock(renderMutex);
    if (enableFsrUpscaling != enabled) {
      enableFsrUpscaling = enabled;
      LOGI("Vulkan FSR upscaling: %s", enabled ? "enabled" : "disabled");
    }
  }

  void setPostProcessing(int sharpeningMode, float sharpeningStrength,
                         bool colorPostProcessing, int hdrConversionMode,
                         float saturation, float vibrance) {
    std::lock_guard<std::mutex> lock(renderMutex);
    (void)hdrConversionMode; // Legacy UI value; native PQ is now automatic.
    float nextSaturation = clampFloat(saturation, 0.0f, 2.0f);
    float nextVibrance = clampFloat(vibrance, -1.0f, 1.0f);
    if (this->enableColorPostProcessing != colorPostProcessing ||
        std::fabs(this->colorSaturation - nextSaturation) > 0.0001f ||
        std::fabs(this->colorVibrance - nextVibrance) > 0.0001f) {
      hdrColorLutDirty = true;
    }
    this->sharpeningMode = std::max(0, std::min(sharpeningMode, 2));
    this->sharpeningStrength = clampFloat(sharpeningStrength, 0.0f, 1.0f);
    this->enableColorPostProcessing = colorPostProcessing;
    this->colorSaturation = nextSaturation;
    this->colorVibrance = nextVibrance;
  }

  // Forward live HDR SEI static metadata from the HEVC bitstream.
  // metadata: 12 int16_t values in little-endian order (CTA-861.3 / SMPTE 2086
  // units)
  void updateHdrMetadata(const int16_t *metadata) {
    std::lock_guard<std::mutex> lock(renderMutex);
    if (!metadata)
      return;
    std::memcpy(streamHdrMetadata, metadata, sizeof(streamHdrMetadata));
    hasStreamHdrMetadata = true;
    applyStreamHdrMetadata();
  }

  void applyStreamHdrMetadata() {
    // Linear scRGB carries absolute luminance in the pixel values (1.0 =
    // 80 nits). Attaching HDR10/PQ mastering metadata to that swapchain can
    // make Android/Qualcomm treat the already-linear signal as PQ again.
    if (hdrScRgbOutput || !hasStreamHdrMetadata || !vkSetHdrMetadataEXT ||
        swapchain == VK_NULL_HANDLE)
      return;
    VkHdrMetadataEXT hdr{};
    hdr.sType = VK_STRUCTURE_TYPE_HDR_METADATA_EXT;
    hdr.displayPrimaryRed = {(uint16_t)streamHdrMetadata[0] * 0.00002f,
                             (uint16_t)streamHdrMetadata[1] * 0.00002f};
    hdr.displayPrimaryGreen = {(uint16_t)streamHdrMetadata[2] * 0.00002f,
                               (uint16_t)streamHdrMetadata[3] * 0.00002f};
    hdr.displayPrimaryBlue = {(uint16_t)streamHdrMetadata[4] * 0.00002f,
                              (uint16_t)streamHdrMetadata[5] * 0.00002f};
    hdr.whitePoint = {(uint16_t)streamHdrMetadata[6] * 0.00002f,
                      (uint16_t)streamHdrMetadata[7] * 0.00002f};
    hdr.maxLuminance = (float)(uint16_t)streamHdrMetadata[8];
    hdr.minLuminance = (uint16_t)streamHdrMetadata[9] * 0.0001f;
    hdr.maxContentLightLevel = (float)(uint16_t)streamHdrMetadata[10];
    hdr.maxFrameAverageLightLevel = (uint16_t)streamHdrMetadata[11];
    vkSetHdrMetadataEXT(device, 1, &swapchain, &hdr);
  }

  void setWindow(ANativeWindow *win) {
    std::lock_guard<std::mutex> lock(renderMutex);
    if (!instance || !device) {
      if (win)
        ANativeWindow_release(win);
      return;
    }

    if (win == nullptr) {
      if (window || surface != VK_NULL_HANDLE || swapchain != VK_NULL_HANDLE) {
        vkDeviceWaitIdle(device);
        destroySwapchainResources();
        if (surface != VK_NULL_HANDLE) {
          vkDestroySurfaceKHR(instance, surface, nullptr);
          surface = VK_NULL_HANDLE;
        }
        if (window) {
          ANativeWindow_release(window);
          window = nullptr;
        }
      }
      return;
    }

    if (window == win) {
      ANativeWindow_release(win);
      return;
    }

    if (window && window != win) {
      vkDeviceWaitIdle(device);
      destroySwapchainResources();
      if (surface != VK_NULL_HANDLE) {
        vkDestroySurfaceKHR(instance, surface, nullptr);
        surface = VK_NULL_HANDLE;
      }
      ANativeWindow_release(window);
    }
    window = win;
    if (window) {
      hdrDataspaceSet = false;
      createSurface();
      if (surface) {
        createSwapchainResources();
      }
    }
  }

  void updateVideoSize(int w, int h) {
    std::lock_guard<std::mutex> lock(renderMutex);
    frameWidth = w;
    frameHeight = h;
  }

  jobject getInputSurface(JNIEnv *env, int width, int height) {
    std::unique_lock<std::mutex> stateLock(stateMutex);
    std::unique_lock<std::mutex> renderLock(renderMutex);
    if (stopping || !isReady() || width <= 0 || height <= 0 ||
        !s_nativeWindowToSurface || !s_imageReaderNewWithUsage ||
        !s_imageReaderSetImageListener || !s_imageReaderGetWindow ||
        !s_imageReaderAcquireLatestImageAsync || !s_imageGetHardwareBuffer ||
        !s_imageDelete || !s_imageReaderDelete)
      return nullptr;

    if (imageReader && inputWidth == width && inputHeight == height)
      return s_nativeWindowToSurface(env, inputWindow);

    destroyInputReaderLocked();

    const int maxImages = getInputReaderMaxImagesLocked();
    media_status_t status = s_imageReaderNewWithUsage(
        width, height, AIMAGE_FORMAT_PRIVATE,
        AHARDWAREBUFFER_USAGE_GPU_SAMPLED_IMAGE, maxImages, &imageReader);
    if (status != AMEDIA_OK || !imageReader) {
      LOGE("AImageReader_newWithUsage failed: %d", status);
      imageReader = nullptr;
      return nullptr;
    }

    AImageReader_ImageListener listener{};
    listener.context = this;
    listener.onImageAvailable = handleImageAvailable;
    status = s_imageReaderSetImageListener(imageReader, &listener);
    if (status != AMEDIA_OK) {
      LOGE("AImageReader_setImageListener failed: %d", status);
      destroyInputReaderLocked();
      return nullptr;
    }

    status = s_imageReaderGetWindow(imageReader, &inputWindow);
    if (status != AMEDIA_OK || !inputWindow) {
      LOGE("AImageReader_getWindow failed: %d", status);
      destroyInputReaderLocked();
      return nullptr;
    }

    inputWidth = width;
    inputHeight = height;
    inFlightImages.assign(requestedFrameContextCount, nullptr);
    LOGI("Created native ImageReader: %dx%d, maxImages=%d, frameContexts=%d, "
         "pacing=%d",
         width, height, maxImages, requestedFrameContextCount,
         vulkanFramePacing);
    return s_nativeWindowToSurface(env, inputWindow);
  }

  int drainSubmittedFrameCount() {
    return (int)submittedFrameCount.exchange(0, std::memory_order_relaxed);
  }

  int drainDroppedFrameCount() {
    uint32_t contentionAdmits =
        precheckContentionAdmitCount.exchange(0, std::memory_order_relaxed);
    uint32_t busyDrops =
        precheckBusyDropCount.exchange(0, std::memory_order_relaxed);
    if (contentionAdmits != 0 || busyDrops != 0) {
      LOGI("[PACING] RAW precheck: mutex-contention admitted=%u, "
           "all-contexts-busy dropped=%u",
           contentionAdmits, busyDrops);
    }
    return (int)droppedFrameCount.exchange(0, std::memory_order_relaxed);
  }

  void destroy() {
    if (stopping.exchange(true))
      return;

    std::unique_lock<std::mutex> stateLock(stateMutex);
    std::unique_lock<std::mutex> renderLock(renderMutex);
    destroyInputReaderLocked();
    closePerformanceHintSessionLocked();

    if (device != VK_NULL_HANDLE) {
      vkDeviceWaitIdle(device);
      destroySwapchainResources();

      if (pipelineCache != VK_NULL_HANDLE) {
        savePipelineCache();
        if (vkDestroyPipelineCache)
          vkDestroyPipelineCache(device, pipelineCache, nullptr);
        pipelineCache = VK_NULL_HANDLE;
      }
      if (surface != VK_NULL_HANDLE) {
        vkDestroySurfaceKHR(instance, surface, nullptr);
        surface = VK_NULL_HANDLE;
      }
      if (window != nullptr) {
        ANativeWindow_release(window);
        window = nullptr;
      }

      vkDestroyDevice(device, nullptr);
      device = VK_NULL_HANDLE;
    }
    if (instance != VK_NULL_HANDLE) {
      vkDestroyInstance(instance, nullptr);
      instance = VK_NULL_HANDLE;
    }
  }

  bool canAcceptFrame() {
    // RAW MAILBOX callers must never stall behind native command recording.
    // Mutex contention does not mean the GPU context is busy. Admit the frame
    // to ImageReader so acquireLatestImageAsync() can coalesce it while the
    // current callback finishes; pre-dropping here can cause phase-locked stutter
    // in one-context mode when frames arrived during vkQueuePresentKHR().
    if (stopping.load(std::memory_order_relaxed))
      return false;
    std::unique_lock<std::mutex> lock(renderMutex, std::try_to_lock);
    if (!lock.owns_lock()) {
      precheckContentionAdmitCount.fetch_add(1, std::memory_order_relaxed);
      return true;
    }
    if (stopping.load(std::memory_order_relaxed) || !isReady() ||
        swapchain == VK_NULL_HANDLE || fencesInFlight.empty())
      return false;

    // Let drawFrame() handle setup/recovery paths that need an actual frame.
    if (needsSwapchainRecreation || !pipelineReady || isSharedSwapchain)
      return true;

    VkResult firstFenceError = VK_SUCCESS;
    bool foundReadyContext =
        findReadyFrameContextLocked(nullptr, &firstFenceError);

    // Only pre-drop when every context is genuinely busy. Fence errors should
    // flow into drawFrame() so its recovery/logging path remains authoritative.
    if (!foundReadyContext && firstFenceError == VK_SUCCESS) {
      precheckBusyDropCount.fetch_add(1, std::memory_order_relaxed);
      return false;
    }
    return true;
  }

private:
  bool waitForLsfgPresentSubmissionsLocked() {
    for (LsfgPresentContext &context : lsfgPresentContexts) {
      if (!context.inFlight)
        continue;
      VkResult result = vkWaitForFences(device, 1, &context.completionFence,
                                        VK_TRUE, UINT64_MAX);
      if (result != VK_SUCCESS) {
        LOGE("LSFG present fence wait failed: %d", result);
        return false;
      }
      context.inFlight = false;
    }
    return true;
  }

  void destroyLsfgPresentContextsLocked() {
    std::vector<VkCommandBuffer> buffers;
    buffers.reserve(lsfgPresentContexts.size());
    for (LsfgPresentContext &context : lsfgPresentContexts) {
      if (context.commandBuffer != VK_NULL_HANDLE)
        buffers.push_back(context.commandBuffer);
      if (context.imageAvailable != VK_NULL_HANDLE)
        vkDestroySemaphore(device, context.imageAvailable, nullptr);
      if (context.completionFence != VK_NULL_HANDLE)
        vkDestroyFence(device, context.completionFence, nullptr);
    }
    if (!buffers.empty() && commandPool != VK_NULL_HANDLE)
      vkFreeCommandBuffers(device, commandPool,
                           static_cast<uint32_t>(buffers.size()),
                           buffers.data());
    lsfgPresentContexts.clear();
    lsfgNextPresentContext = 0;
  }

  bool createLsfgPresentContextsLocked() {
    destroyLsfgPresentContextsLocked();

    // Two contexts are sufficient for x2: one generated frame and one real
    // frame are submitted per source frame. Their fences cover only the GPU
    // blits, not scanout, so the next source frame can overlap display.
    constexpr uint32_t kPresentContextCount = 2;
    lsfgPresentContexts.resize(kPresentContextCount);
    std::vector<VkCommandBuffer> buffers(kPresentContextCount);
    VkCommandBufferAllocateInfo allocation{};
    allocation.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    allocation.commandPool = commandPool;
    allocation.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    allocation.commandBufferCount = kPresentContextCount;
    VkResult result =
        vkAllocateCommandBuffers(device, &allocation, buffers.data());
    if (result != VK_SUCCESS) {
      LOGE("Unable to allocate LSFG present command buffers: %d", result);
      lsfgPresentContexts.clear();
      return false;
    }
    for (uint32_t i = 0; i < kPresentContextCount; ++i)
      lsfgPresentContexts[i].commandBuffer = buffers[i];

    VkSemaphoreCreateInfo semaphoreInfo{};
    semaphoreInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;
    VkFenceCreateInfo fenceInfo{};
    fenceInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
    fenceInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;
    for (uint32_t i = 0; i < kPresentContextCount; ++i) {
      LsfgPresentContext &context = lsfgPresentContexts[i];
      if (vkCreateSemaphore(device, &semaphoreInfo, nullptr,
                            &context.imageAvailable) != VK_SUCCESS ||
          vkCreateFence(device, &fenceInfo, nullptr,
                        &context.completionFence) != VK_SUCCESS) {
        LOGE("Unable to create LSFG present synchronization context");
        destroyLsfgPresentContextsLocked();
        return false;
      }
    }
    const char *modeName = lsfgPresentationMode == VULKAN_PACING_IMMEDIATE
                               ? "IMMEDIATE"
                           : lsfgPresentationMode == VULKAN_PACING_RAW_MAILBOX
                               ? "RAW MAILBOX"
                               : "FIFO";
    LOGI("Created %u asynchronous LSFG %s present contexts",
         kPresentContextCount, modeName);
    return true;
  }

  bool findReadyFrameContextLocked(size_t *frameSlot,
                                   VkResult *firstFenceError) const {
    if (fencesInFlight.empty())
      return false;

    size_t readySlot = currentFrame % fencesInFlight.size();
    VkResult firstError = VK_SUCCESS;

    // Never wait for a submit. With multiple contexts, scan once from the
    // round-robin cursor so a busy slot cannot hide another ready context.
    for (size_t offset = 0; offset < fencesInFlight.size(); offset++) {
      size_t candidate = (currentFrame + offset) % fencesInFlight.size();
      VkResult status = vkGetFenceStatus(device, fencesInFlight[candidate]);
      if (status == VK_SUCCESS) {
        readySlot = candidate;
        if (frameSlot)
          *frameSlot = readySlot;
        if (firstFenceError)
          *firstFenceError = VK_SUCCESS;
        return true;
      }
      if (status != VK_NOT_READY && firstError == VK_SUCCESS)
        firstError = status;
    }

    if (frameSlot)
      *frameSlot = readySlot;
    if (firstFenceError)
      *firstFenceError = firstError;
    return false;
  }

  size_t releaseCompletedInputImagesLocked() {
    // With two frame contexts, retaining the completed slot's AImage until
    // after the next submit leaves only one free ImageReader acquisition.
    // acquireLatestImageAsync() needs two free acquisitions to discard an
    // older queued image, so reclaim completed inputs before acquiring. The
    // imported AHB cache owns its own reference and the signaled frame fence
    // guarantees that sampling from this input has finished.
    size_t count = std::min(inFlightImages.size(), fencesInFlight.size());
    size_t readyFrameSlot = SIZE_MAX;
    for (size_t offset = 0; offset < count; offset++) {
      size_t candidate = (currentFrame + offset) % count;
      if (vkGetFenceStatus(device, fencesInFlight[candidate]) == VK_SUCCESS) {
        if (readyFrameSlot == SIZE_MAX)
          readyFrameSlot = candidate;
        if (inFlightImages[candidate]) {
          s_imageDelete(inFlightImages[candidate]);
          inFlightImages[candidate] = nullptr;
        }
      }
    }
    return readyFrameSlot;
  }

  bool renderDecodedFrameToLsfgLocked(AHardwareBuffer *decoderBuffer,
                                       int decoderFenceFd,
                                       unsigned *currentSlot) {
    if (decoderFenceFd >= 0) {
      pollfd fencePoll{decoderFenceFd, POLLIN, 0};
      // LSFG intentionally delays the real frame by one source interval. A
      // bounded CPU wait here simplifies correct cross-device AHB ownership
      // without adding latency beyond that intentional frame.
      if (poll(&fencePoll, 1, 1000) != 1 || !(fencePoll.revents & POLLIN)) {
        LOGW("LSFG decoder fence timed out");
        return false;
      }
    }

    // The main and LSFG Vulkan devices share these AHardwareBuffers. Wait only
    // for the preceding transfer command fences before either device writes
    // them again. Unlike vkQueueWaitIdle(), these fences do not wait for FIFO
    // scanout and therefore preserve overlap with the 120 Hz display.
    if (!waitForLsfgPresentSubmissionsLocked())
      return false;

    ImportedImage decoder = importAHardwareBuffer(decoderBuffer);
    if (decoder.image == VK_NULL_HANDLE || descriptorSets.empty() ||
        commandBuffers.empty())
      return false;
    updateDescriptorSet(descriptorSets[0], decoder.view);
    lastBoundViews[0] = decoder.view;

    const unsigned newSlot =
        lsfgSeeded ? static_cast<unsigned>(lsfgGeneratedFrameCount & 1u) : 0u;
    const unsigned passCount = lsfgSeeded ? 1u : 2u;
    VkCommandBuffer commandBuffer = commandBuffers[0];
    vkResetCommandBuffer(commandBuffer, 0);
    VkCommandBufferBeginInfo begin{};
    begin.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    begin.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    if (vkBeginCommandBuffer(commandBuffer, &begin) != VK_SUCCESS)
      return false;

    VkImageMemoryBarrier decoderBarrier{};
    decoderBarrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
    decoderBarrier.srcAccessMask = VK_ACCESS_MEMORY_WRITE_BIT;
    decoderBarrier.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;
    decoderBarrier.oldLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    decoderBarrier.newLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
    decoderBarrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    decoderBarrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    decoderBarrier.image = decoder.image;
    decoderBarrier.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    decoderBarrier.subresourceRange.levelCount = 1;
    decoderBarrier.subresourceRange.layerCount = 1;
    vkCmdPipelineBarrier(commandBuffer, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
                         VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT,
                         VK_DEPENDENCY_BY_REGION_BIT, 0, nullptr, 0, nullptr,
                         1, &decoderBarrier);

    const bool colorAdjustmentActive = isColorAdjustmentActiveLocked();
    ShaderPushConstants constants{};
    constants.enableFsr = enableFsrUpscaling ? 1 : 0;
    constants.sharpeningMode = sharpeningMode;
    constants.colorPostProcessing = colorAdjustmentActive ? 1 : 0;
    constants.isHdr = isHdr ? 1 : 0;
    constants.inputWidth =
        static_cast<float>(frameWidth > 0 ? frameWidth : inputWidth);
    constants.inputHeight =
        static_cast<float>(frameHeight > 0 ? frameHeight : inputHeight);
    constants.outputWidth = static_cast<float>(swapchainExtent.width);
    constants.outputHeight = static_cast<float>(swapchainExtent.height);
    constants.sharpeningStrength = sharpeningStrength;
    constants.saturation = enableColorPostProcessing ? colorSaturation : 1.0f;
    constants.vibrance = enableColorPostProcessing ? colorVibrance : 0.0f;

    for (unsigned pass = 0; pass < passCount; ++pass) {
      const unsigned slot = lsfgSeeded ? newSlot : pass;
      VkImageMemoryBarrier acquire{};
      acquire.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
      acquire.srcAccessMask = 0;
      acquire.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
      acquire.oldLayout = VK_IMAGE_LAYOUT_UNDEFINED;
      acquire.newLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
      acquire.srcQueueFamilyIndex = VK_QUEUE_FAMILY_EXTERNAL;
      acquire.dstQueueFamilyIndex = graphicsQueueFamilyIndex;
      acquire.image = lsfgInputs[slot].image;
      acquire.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
      acquire.subresourceRange.levelCount = 1;
      acquire.subresourceRange.layerCount = 1;
      vkCmdPipelineBarrier(commandBuffer, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
                           VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT, 0, 0,
                           nullptr, 0, nullptr, 1, &acquire);

      VkRenderPassBeginInfo render{};
      render.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
      render.renderPass = lsfgRenderPass;
      render.framebuffer = lsfgInputs[slot].framebuffer;
      render.renderArea.extent = swapchainExtent;
      vkCmdBeginRenderPass(commandBuffer, &render, VK_SUBPASS_CONTENTS_INLINE);
      vkCmdBindPipeline(commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS,
                        graphicsPipeline);
      VkDescriptorSet descriptorSet = descriptorSets[0];
      vkCmdBindDescriptorSets(commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS,
                              pipelineLayout, 0, 1, &descriptorSet, 0, nullptr);
      vkCmdPushConstants(commandBuffer, pipelineLayout,
                         VK_SHADER_STAGE_FRAGMENT_BIT, 0, sizeof(constants),
                         &constants);
      vkCmdDraw(commandBuffer, 3, 1, 0, 0);
      vkCmdEndRenderPass(commandBuffer);

      VkImageMemoryBarrier release{};
      release.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
      release.srcAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
      release.dstAccessMask = 0;
      release.oldLayout = VK_IMAGE_LAYOUT_GENERAL;
      release.newLayout = VK_IMAGE_LAYOUT_GENERAL;
      release.srcQueueFamilyIndex = graphicsQueueFamilyIndex;
      release.dstQueueFamilyIndex = VK_QUEUE_FAMILY_EXTERNAL;
      release.image = lsfgInputs[slot].image;
      release.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
      release.subresourceRange.levelCount = 1;
      release.subresourceRange.layerCount = 1;
      vkCmdPipelineBarrier(commandBuffer,
                           VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT,
                           VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT, 0, 0, nullptr,
                           0, nullptr, 1, &release);
    }
    if (vkEndCommandBuffer(commandBuffer) != VK_SUCCESS)
      return false;

    VkSubmitInfo submit{};
    submit.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    submit.commandBufferCount = 1;
    submit.pCommandBuffers = &commandBuffer;
    VkFence fence = fencesInFlight[0];
    vkResetFences(device, 1, &fence);
    if (vkQueueSubmit(graphicsQueue, 1, &submit, fence) != VK_SUCCESS ||
        vkWaitForFences(device, 1, &fence, VK_TRUE, UINT64_MAX) != VK_SUCCESS)
      return false;
    *currentSlot = newSlot;
    return true;
  }

  bool presentLsfgImageLocked(const LsfgImportedImage &source) {
    if (lsfgPresentContexts.empty())
      return false;
    LsfgPresentContext &context =
        lsfgPresentContexts[lsfgNextPresentContext %
                            lsfgPresentContexts.size()];
    if (context.inFlight) {
      VkResult waitResult = vkWaitForFences(
          device, 1, &context.completionFence, VK_TRUE, UINT64_MAX);
      if (waitResult != VK_SUCCESS) {
        LOGE("LSFG present context wait failed: %d", waitResult);
        return false;
      }
      context.inFlight = false;
    }

    uint32_t imageIndex = 0;
    VkSemaphore available = context.imageAvailable;
    const bool lowLatencyPresentation =
        lsfgPresentationMode != VULKAN_PACING_FIFO;
    const uint64_t acquireTimeoutNs = lowLatencyPresentation ? 0 : UINT64_MAX;
    VkResult result = vkAcquireNextImageKHR(device, swapchain, acquireTimeoutNs,
                                            available, VK_NULL_HANDLE,
                                            &imageIndex);
    if (result == VK_TIMEOUT || result == VK_NOT_READY) {
      logDroppedFrame("LSFG low-latency swapchain busy", result);
      return false;
    }
    if (result != VK_SUCCESS && result != VK_SUBOPTIMAL_KHR)
      return false;

    VkCommandBuffer commandBuffer = context.commandBuffer;
    vkResetCommandBuffer(commandBuffer, 0);
    VkCommandBufferBeginInfo begin{};
    begin.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    begin.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    vkBeginCommandBuffer(commandBuffer, &begin);

    VkImageMemoryBarrier barriers[2]{};
    barriers[0].sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
    barriers[0].srcAccessMask = 0;
    barriers[0].dstAccessMask = VK_ACCESS_TRANSFER_READ_BIT;
    barriers[0].oldLayout = VK_IMAGE_LAYOUT_GENERAL;
    barriers[0].newLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
    barriers[0].srcQueueFamilyIndex = VK_QUEUE_FAMILY_EXTERNAL;
    barriers[0].dstQueueFamilyIndex = graphicsQueueFamilyIndex;
    barriers[0].image = source.image;
    barriers[0].subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    barriers[0].subresourceRange.levelCount = 1;
    barriers[0].subresourceRange.layerCount = 1;
    barriers[1].sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
    barriers[1].dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
    barriers[1].oldLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    barriers[1].newLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
    barriers[1].srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    barriers[1].dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    barriers[1].image = swapchainImages[imageIndex];
    barriers[1].subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    barriers[1].subresourceRange.levelCount = 1;
    barriers[1].subresourceRange.layerCount = 1;
    vkCmdPipelineBarrier(commandBuffer, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
                         VK_PIPELINE_STAGE_TRANSFER_BIT, 0, 0, nullptr, 0,
                         nullptr, 2, barriers);

    VkImageBlit blit{};
    blit.srcSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    blit.srcSubresource.layerCount = 1;
    blit.srcOffsets[1] = {static_cast<int32_t>(swapchainExtent.width),
                          static_cast<int32_t>(swapchainExtent.height), 1};
    blit.dstSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    blit.dstSubresource.layerCount = 1;
    blit.dstOffsets[1] = blit.srcOffsets[1];
    vkCmdBlitImage(commandBuffer, source.image,
                   VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                   swapchainImages[imageIndex],
                   VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &blit,
                   VK_FILTER_NEAREST);

    VkImageMemoryBarrier releases[2]{};
    releases[0].sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
    releases[0].srcAccessMask = VK_ACCESS_TRANSFER_READ_BIT;
    releases[0].oldLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
    releases[0].newLayout = VK_IMAGE_LAYOUT_GENERAL;
    releases[0].srcQueueFamilyIndex = graphicsQueueFamilyIndex;
    releases[0].dstQueueFamilyIndex = VK_QUEUE_FAMILY_EXTERNAL;
    releases[0].image = source.image;
    releases[0].subresourceRange = barriers[0].subresourceRange;
    releases[1].sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
    releases[1].srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
    releases[1].oldLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
    releases[1].newLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;
    releases[1].srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    releases[1].dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    releases[1].image = swapchainImages[imageIndex];
    releases[1].subresourceRange = barriers[1].subresourceRange;
    vkCmdPipelineBarrier(commandBuffer, VK_PIPELINE_STAGE_TRANSFER_BIT,
                         VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT, 0, 0, nullptr,
                         0, nullptr, 2, releases);
    vkEndCommandBuffer(commandBuffer);

    VkPipelineStageFlags waitStage = VK_PIPELINE_STAGE_TRANSFER_BIT;
    VkSemaphore finished = semaphoresRenderFinished[imageIndex];
    VkSubmitInfo submit{};
    submit.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    submit.waitSemaphoreCount = 1;
    submit.pWaitSemaphores = &available;
    submit.pWaitDstStageMask = &waitStage;
    submit.commandBufferCount = 1;
    submit.pCommandBuffers = &commandBuffer;
    submit.signalSemaphoreCount = 1;
    submit.pSignalSemaphores = &finished;
    vkResetFences(device, 1, &context.completionFence);
    if (vkQueueSubmit(graphicsQueue, 1, &submit, context.completionFence) !=
        VK_SUCCESS)
      return false;
    context.inFlight = true;
    VkPresentInfoKHR present{};
    present.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
    present.waitSemaphoreCount = 1;
    present.pWaitSemaphores = &finished;
    present.swapchainCount = 1;
    present.pSwapchains = &swapchain;
    present.pImageIndices = &imageIndex;
    result = vkQueuePresentKHR(graphicsQueue, &present);
    lsfgNextPresentContext =
        (lsfgNextPresentContext + 1) % lsfgPresentContexts.size();
    return result == VK_SUCCESS || result == VK_SUBOPTIMAL_KHR;
  }

  bool drawFrameLsfgLocked(AHardwareBuffer *buffer, int decoderFenceFd,
                           size_t *submittedSlot) {
    unsigned currentSlot = 0;
    if (!renderDecodedFrameToLsfgLocked(buffer, decoderFenceFd, &currentSlot))
      return false;
    lsfgRealFrameCount++;

    bool presented = false;
    if (!lsfgSeeded) {
      // The first frame has no predecessor. Both inputs were seeded with the
      // same real image; present it once and begin interpolation next frame.
      lsfgSeeded = true;
      presented = presentLsfgImageLocked(lsfgInputs[currentSlot]);
    } else {
      if (!lsfgGenerator.generate()) {
        LOGE("LSFG generation failed; disabling for this stream: %s",
             lsfgGenerator.lastError().c_str());
        lsfgDisabledForSession = true;
        return false;
      }
      lsfgGeneratedFrameCount++;
      const bool generatedPresented = presentLsfgImageLocked(lsfgOutput);
      const bool realPresented = presentLsfgImageLocked(lsfgInputs[currentSlot]);
      if (generatedPresented) {
        // onImageAvailable() counts the real source frame. Count this extra
        // presentation here so the performance overlay reports ~120 rendered
        // FPS for a healthy 60 -> 120 x2 session.
        submittedFrameCount.fetch_add(1, std::memory_order_relaxed);
      }
      presented = generatedPresented && realPresented;
      if ((lsfgGeneratedFrameCount % 120) == 0) {
        LOGI("[PERF] LSFG x2 totals: real=%llu generated=%llu",
             (unsigned long long)lsfgRealFrameCount,
             (unsigned long long)lsfgGeneratedFrameCount);
      }
    }
    if (presented && submittedSlot)
      *submittedSlot = 0;
    return presented;
  }

  bool drawFrame(AHardwareBuffer *buffer, int acquireFenceFd,
                 size_t *submittedSlot, size_t knownReadyFrameSlot) {
    // The caller transfers ownership of this duplicate. Vulkan consumes it
    // after a successful SYNC_FD import; ScopedFd closes it on drop paths.
    ScopedFd decoderFence(acquireFenceFd);

    if (!device || !buffer)
      return false;

    if (needsSwapchainRecreation) {
      needsSwapchainRecreation = false;
      recreateSwapchain();
    }

    if (!swapchain)
      return false;

    if (!pipelineReady) {
      ensurePipelineForExternalFormat(buffer);
      if (!pipelineReady)
        return false;
    }

    bool colorAdjustmentActive = isColorAdjustmentActiveLocked();
    if (isHdr && colorAdjustmentActive && hdrColorLutDirty) {
      VkImageView previousView = hdrColorLutView;
      if (!ensureHdrColorLut(true))
        return false;
      if (hdrColorLutView != previousView)
        updateHdrColorLutDescriptors();
    }
    if (!ensureGraphicsPipelineVariantLocked())
      return false;

    if (enableLsfg && !lsfgDisabledForSession) {
      if (ensureLsfgResourcesLocked()) {
        return drawFrameLsfgLocked(buffer, decoderFence.get(), submittedSlot);
      }
      LOGW("LSFG requested but unavailable; using normal Vulkan rendering");
      lsfgDisabledForSession = true;
    }

    if (fencesInFlight.empty())
      return false;

    uint32_t imageIndex;
    size_t frameSlot = currentFrame % fencesInFlight.size();
    VkResult firstFenceError = VK_SUCCESS;

    // A signaled fence cannot become unsignaled while renderMutex is held.
    // Reuse the result from input reclamation to avoid immediately repeating
    // the same driver fence queries on the normal successful path. If no slot
    // was ready then, rescan here so a fence that completed while acquiring
    // the latest decoder image can still be used.
    bool foundReadyContext = knownReadyFrameSlot < fencesInFlight.size();
    if (foundReadyContext) {
      frameSlot = knownReadyFrameSlot;
    } else {
      foundReadyContext =
          findReadyFrameContextLocked(&frameSlot, &firstFenceError);
    }

    if (!foundReadyContext && firstFenceError == VK_SUCCESS) {
      gpuBusyDropCount++;
      logDroppedFrame("GPU busy");
      return false;
    }
    if (!foundReadyContext) {
      logDroppedFrame("fence status error", firstFenceError);
      return false;
    }

    VkSemaphore imageAvailableSemaphore = semaphoresImageAvailable[frameSlot];
    VkFence fence = fencesInFlight[frameSlot];

    if (isSharedSwapchain) {
      // SHARED mode: single image always at index 0, no acquire needed.
      // The image is perpetually available — no queue, no blocking.
      imageIndex = 0;
    } else {
      // OPTIMIZED: Non-blocking acquire for MAILBOX. With 5 driver-forced
      // images, one is almost always available. If not, skip immediately
      // instead of blocking past the 8.33ms frame budget.
      const uint64_t acquireTimeoutNs = 0;
      VkResult result = vkAcquireNextImageKHR(device, swapchain,
                                              acquireTimeoutNs,
                                              imageAvailableSemaphore,
                                              VK_NULL_HANDLE, &imageIndex);
      if (result == VK_TIMEOUT || result == VK_NOT_READY) {
        acquireDropCount++;
        logDroppedFrame("no swapchain image");
        return false;
      }
      if (result != VK_SUCCESS && result != VK_SUBOPTIMAL_KHR) {
        acquireDropCount++;
        logDroppedFrame("swapchain acquire error", result);
        return false;
      }
    }

    // Import AHardwareBuffer — returns cached entry if already imported.
    ImportedImage importedImage = importAHardwareBuffer(buffer);
    if (importedImage.image == VK_NULL_HANDLE)
      return false;

    // OPTIMIZED: Only call vkUpdateDescriptorSets when the image view actually
    // changes. MediaCodec reuses AHBs from a fixed pool so after warmup this
    // branch is almost never taken — eliminates a driver round-trip every
    // frame.
    if (frameSlot >= descriptorSets.size()) {
      return false;
    }
    if (importedImage.view != lastBoundViews[frameSlot]) {
      updateDescriptorSet(descriptorSets[frameSlot], importedImage.view);
      lastBoundViews[frameSlot] = importedImage.view;
    }

    // Command buffers are frame-context resources. The frame fence above
    // guarantees this command buffer is no longer pending before it is reset.
    VkCommandBuffer cb = commandBuffers[frameSlot];
    vkResetCommandBuffer(cb, 0);

    VkCommandBufferBeginInfo beginInfo{};
    beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    vkBeginCommandBuffer(cb, &beginInfo);

    // The decoder acquire fence is imported as a submit wait semaphore. This
    // barrier handles the external-write to sampled-read memory dependency
    // without a CPU wait.
    if (hasSync2 && vkCmdPipelineBarrier2KHR) {
      VkImageMemoryBarrier2KHR barrier2{};
      barrier2.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2_KHR;
      barrier2.srcStageMask = VK_PIPELINE_STAGE_2_NONE_KHR;
      barrier2.srcAccessMask = VK_ACCESS_2_MEMORY_WRITE_BIT_KHR;
      barrier2.dstStageMask = VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT_KHR;
      barrier2.dstAccessMask = VK_ACCESS_2_SHADER_SAMPLED_READ_BIT_KHR;
      barrier2.oldLayout = VK_IMAGE_LAYOUT_UNDEFINED;
      barrier2.newLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
      barrier2.image = importedImage.image;
      barrier2.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
      barrier2.subresourceRange.levelCount = 1;
      barrier2.subresourceRange.layerCount = 1;

      VkDependencyInfoKHR dependencyInfo{};
      dependencyInfo.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO_KHR;
      dependencyInfo.dependencyFlags = VK_DEPENDENCY_BY_REGION_BIT;
      dependencyInfo.imageMemoryBarrierCount = 1;
      dependencyInfo.pImageMemoryBarriers = &barrier2;

      vkCmdPipelineBarrier2KHR(cb, &dependencyInfo);
    } else {
      VkImageMemoryBarrier imageBarrier{};
      imageBarrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
      imageBarrier.oldLayout = VK_IMAGE_LAYOUT_UNDEFINED;
      imageBarrier.newLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
      imageBarrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
      imageBarrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
      imageBarrier.image = importedImage.image;
      imageBarrier.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
      imageBarrier.subresourceRange.baseMipLevel = 0;
      imageBarrier.subresourceRange.levelCount = 1;
      imageBarrier.subresourceRange.baseArrayLayer = 0;
      imageBarrier.subresourceRange.layerCount = 1;
      imageBarrier.srcAccessMask = VK_ACCESS_MEMORY_WRITE_BIT;
      imageBarrier.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;

      vkCmdPipelineBarrier(
          cb,
          VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,     // External write already done
          VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT,  // Before fragment shader reads
          VK_DEPENDENCY_BY_REGION_BIT,            // Tile-based GPU optimization
          0, nullptr, 0, nullptr, 1, &imageBarrier);
    }

    VkRenderPassBeginInfo rpBegin{};
    rpBegin.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
    rpBegin.renderPass = renderPass;
    rpBegin.framebuffer = swapchainFramebuffers[imageIndex];
    rpBegin.renderArea.offset = {0, 0};
    rpBegin.renderArea.extent = swapchainExtent;
    rpBegin.clearValueCount = 0;
    rpBegin.pClearValues = nullptr;

    vkCmdBeginRenderPass(cb, &rpBegin, VK_SUBPASS_CONTENTS_INLINE);
    if (graphicsPipeline != VK_NULL_HANDLE) {
      vkCmdBindPipeline(cb, VK_PIPELINE_BIND_POINT_GRAPHICS, graphicsPipeline);

      VkDescriptorSet descriptorSet = descriptorSets[frameSlot];
      vkCmdBindDescriptorSets(cb, VK_PIPELINE_BIND_POINT_GRAPHICS,
                              pipelineLayout, 0, 1, &descriptorSet, 0, nullptr);

      ShaderPushConstants pushConstants{};
      pushConstants.enableFsr = enableFsrUpscaling ? 1 : 0;
      pushConstants.sharpeningMode = sharpeningMode;
      pushConstants.colorPostProcessing = colorAdjustmentActive ? 1 : 0;
      pushConstants.isHdr = isHdr ? 1 : 0;
      pushConstants.inputWidth = (float)(frameWidth > 0 ? frameWidth : inputWidth);
      pushConstants.inputHeight = (float)(frameHeight > 0 ? frameHeight : inputHeight);
      pushConstants.outputWidth = (float)swapchainExtent.width;
      pushConstants.outputHeight = (float)swapchainExtent.height;
      pushConstants.sharpeningStrength = sharpeningStrength;
      pushConstants.saturation = enableColorPostProcessing ? colorSaturation : 1.0f;
      pushConstants.vibrance = enableColorPostProcessing ? colorVibrance : 0.0f;
      vkCmdPushConstants(cb, pipelineLayout, VK_SHADER_STAGE_FRAGMENT_BIT, 0,
                         sizeof(pushConstants), &pushConstants);

      vkCmdDraw(cb, 3, 1, 0, 0); // Full-screen triangle
    }
    vkCmdEndRenderPass(cb);
    vkEndCommandBuffer(cb);

    bool waitForDecoder = false;
    if (decoderFence.get() >= 0) {
      // Two-context rendering often gives the decoder fence enough time to
      // signal before this callback reaches submission. Avoid a temporary
      // semaphore import and an extra GPU wait in that common case. This is a
      // non-blocking readiness check; unsignaled fences retain the existing
      // GPU-side asynchronous wait path.
      pollfd fencePoll{decoderFence.get(), POLLIN, 0};
      int fencePollResult = poll(&fencePoll, 1, 0);
      bool decoderAlreadyReady =
          fencePollResult == 1 && (fencePoll.revents & POLLIN) != 0;

      if (decoderAlreadyReady) {
        // ScopedFd closes the already-signaled duplicate on return.
      } else if (hasExternalSemaphoreFd && vkImportSemaphoreFdKHR) {
        VkImportSemaphoreFdInfoKHR importInfo{};
        importInfo.sType = VK_STRUCTURE_TYPE_IMPORT_SEMAPHORE_FD_INFO_KHR;
        importInfo.semaphore = semaphoresDecoderReady[frameSlot];
        importInfo.flags = VK_SEMAPHORE_IMPORT_TEMPORARY_BIT;
        importInfo.handleType =
            VK_EXTERNAL_SEMAPHORE_HANDLE_TYPE_SYNC_FD_BIT;
        importInfo.fd = decoderFence.get();

        VkResult importResult = vkImportSemaphoreFdKHR(device, &importInfo);
        if (importResult != VK_SUCCESS) {
          logDroppedFrame("decoder fence import error", importResult);
          return false;
        }

        // A successful SYNC_FD import transfers ownership to Vulkan.
        decoderFence.release();
        waitForDecoder = true;
      } else {
        decoderFenceDropCount++;
        logDroppedFrame("decoder fence not ready");
        return false;
      }
    }

    VkSubmitInfo submitInfo{};
    submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    VkSemaphore waitSemaphores[2]{};
    VkPipelineStageFlags waitStages[2]{};
    uint32_t waitCount = 0;
    if (!isSharedSwapchain) {
      waitSemaphores[waitCount] = imageAvailableSemaphore;
      waitStages[waitCount] =
          VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
      waitCount++;
    }
    if (waitForDecoder) {
      waitSemaphores[waitCount] = semaphoresDecoderReady[frameSlot];
      waitStages[waitCount] = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
      waitCount++;
    }
    submitInfo.waitSemaphoreCount = waitCount;
    submitInfo.pWaitSemaphores = waitCount ? waitSemaphores : nullptr;
    submitInfo.pWaitDstStageMask = waitCount ? waitStages : nullptr;
    submitInfo.commandBufferCount = 1;
    submitInfo.pCommandBuffers = &cb;
    // Presentation completion is not covered by the frame-context fence.
    // Associate the present wait semaphore with the acquired swapchain image:
    // reacquiring this image and waiting on imageAvailable guarantees its
    // previous presentation has finished consuming this semaphore.
    VkSemaphore signalSemaphores[] = {
        semaphoresRenderFinished[imageIndex]};
    submitInfo.signalSemaphoreCount = 1;
    submitInfo.pSignalSemaphores = signalSemaphores;

    vkResetFences(device, 1, &fence);
    VkResult submitResult = vkQueueSubmit(graphicsQueue, 1, &submitInfo, fence);
    if (submitResult != VK_SUCCESS) {
      LOGW("[PERF] Queue submit failed: %d", submitResult);
      recoverFrameSyncObjects(frameSlot);
      return false;
    }

    VkPresentInfoKHR presentInfo{};
    presentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
    presentInfo.waitSemaphoreCount = 1;
    presentInfo.pWaitSemaphores = signalSemaphores;
    presentInfo.swapchainCount = 1;
    presentInfo.pSwapchains = &swapchain;
    presentInfo.pImageIndices = &imageIndex;

    VkResult presentResult = VK_SUCCESS;
    if (isSharedSwapchain) {
      // SHARED_DEMAND_REFRESH: present triggers compositor refresh on the
      // single shared image. Lowest possible latency path.
      presentResult = vkQueuePresentKHR(graphicsQueue, &presentInfo);
    } else {
      // FIFO / IMMEDIATE / MAILBOX: raw present with no extra pacing state.
      presentResult = vkQueuePresentKHR(graphicsQueue, &presentInfo);
    }

    if (presentResult == VK_ERROR_OUT_OF_DATE_KHR) {
      needsSwapchainRecreation = true;
    } else if (presentResult != VK_SUCCESS &&
               presentResult != VK_SUBOPTIMAL_KHR) {
      presentFailureCount++;
      LOGW("[PERF] Queue present failed: %d", presentResult);
    }

    currentFrame = (frameSlot + 1) % fencesInFlight.size();
    if (submittedSlot)
      *submittedSlot = frameSlot;
    return true;
  }

  static void handleImageAvailable(void *context, AImageReader *reader) {
    VulkanRenderer *renderer = static_cast<VulkanRenderer *>(context);
    if (renderer)
      renderer->onImageAvailable(reader);
  }

  void onImageAvailable(AImageReader *reader) {
    if (stopping.load(std::memory_order_relaxed))
      return;

    // Lifecycle operations take these locks in the same order. Wait for the
    // render slot before acquiring so acquireLatestImageAsync() can coalesce
    // every frame that arrives while the previous submit/present is finishing.
    // Acquiring first would pin a stale image during this wait, then present it
    // immediately before a newer one, increasing both latency and jitter.
    std::unique_lock<std::mutex> stateLock(stateMutex);
    if (stopping.load(std::memory_order_relaxed) || reader != imageReader)
      return;

    if (!s_imageReaderAcquireLatestImageAsync || !s_imageGetHardwareBuffer ||
        !s_imageDelete)
      return;

    std::unique_lock<std::mutex> renderLock(renderMutex);
    if (stopping.load(std::memory_order_relaxed))
      return;

    size_t readyFrameSlot = releaseCompletedInputImagesLocked();

    AImage *image = nullptr;
    int acquireFenceFd = -1;
    media_status_t status = s_imageReaderAcquireLatestImageAsync(
        reader, &image, &acquireFenceFd);
    if (status != AMEDIA_OK || !image) {
      closeAcquireFenceFd(acquireFenceFd);
      return;
    }

    stateLock.unlock();

    if (!renderThreadConfigured) {
      setpriority(PRIO_PROCESS, 0, -8);
      ensurePerformanceHintSessionLocked();
      renderThreadConfigured = true;
      LOGI("Native ImageReader callback configured for latency-critical work");
    }

    // AImageReader returns a caller-owned fence FD. Samsung tags this FD as a
    // unique_fd on Android 16, so plain close() or direct Vulkan import trips
    // fdsan. Import a normal duplicate and close the original with its current
    // owner tag to avoid both the fdsan abort and a per-frame FD leak.
    int decoderFenceFd = -1;
    if (acquireFenceFd >= 0) {
      decoderFenceFd = fcntl(acquireFenceFd, F_DUPFD_CLOEXEC, 0);
      closeAcquireFenceFd(acquireFenceFd);
      if (decoderFenceFd < 0) {
        s_imageDelete(image);
        droppedFrameCount.fetch_add(1, std::memory_order_relaxed);
        logDroppedFrame("decoder fence duplication failed");
        return;
      }
    }

    AHardwareBuffer *buffer = nullptr;
    if (s_imageGetHardwareBuffer(image, &buffer) != AMEDIA_OK || !buffer) {
      if (decoderFenceFd >= 0)
        close(decoderFenceFd);
      s_imageDelete(image);
      droppedFrameCount.fetch_add(1, std::memory_order_relaxed);
      return;
    }

    if (enableLsfg && s_imageGetTimestamp) {
      int64_t timestampNs = 0;
      if (s_imageGetTimestamp(image, &timestampNs) == AMEDIA_OK &&
          timestampNs > 0) {
        if (lsfgPreviousTimestampNs > 0) {
          const int64_t delta = timestampNs - lsfgPreviousTimestampNs;
          if (delta > 0 && lsfgSourceIntervalNs > 0.0 &&
              delta > lsfgSourceIntervalNs * 1.8) {
            lsfgSeeded = false;
            LOGW("LSFG source gap %.2fms; reseeding both inputs",
                 delta / 1000000.0);
          } else if (delta > 0) {
            lsfgSourceIntervalNs = lsfgSourceIntervalNs == 0.0
                                       ? static_cast<double>(delta)
                                       : lsfgSourceIntervalNs * 0.9 + delta * 0.1;
          }
        }
        lsfgPreviousTimestampNs = timestampNs;
      }
    }

    const uint64_t workStartNs = getMonotonicTimeNs();
    size_t submittedSlot = 0;
    bool submitted =
        drawFrame(buffer, decoderFenceFd, &submittedSlot, readyFrameSlot);
    const uint64_t workDurationNs =
        std::max<uint64_t>(1, getMonotonicTimeNs() - workStartNs);
    if (performanceHintSession && s_reportActualWorkDuration)
      s_reportActualWorkDuration(performanceHintSession,
                                 (int64_t)workDurationNs);

    if (submitted) {
      if (submittedSlot >= inFlightImages.size())
        inFlightImages.resize(submittedSlot + 1, nullptr);
      if (inFlightImages[submittedSlot])
        s_imageDelete(inFlightImages[submittedSlot]);
      inFlightImages[submittedSlot] = image;
      submittedFrameCount.fetch_add(1, std::memory_order_relaxed);
    } else {
      s_imageDelete(image);
      droppedFrameCount.fetch_add(1, std::memory_order_relaxed);
    }
  }

  void ensurePerformanceHintSessionLocked() {
    if (performanceHintSession || !s_getPerformanceHintManager ||
        !s_createPerformanceHintSession)
      return;

    APerformanceHintManager *manager = s_getPerformanceHintManager();
    if (!manager)
      return;

    const int32_t tid = (int32_t)syscall(__NR_gettid);
    int64_t kTargetWorkDurationNs = 4500000;
    if (vulkanFramePacing == VULKAN_PACING_RAW_MAILBOX ||
        vulkanFramePacing == VULKAN_PACING_IMMEDIATE) {
      kTargetWorkDurationNs = 2500000;
    } else if (vulkanFramePacing == VULKAN_PACING_SHARED_DEMAND) {
      kTargetWorkDurationNs = 2000000;
    }
    performanceHintSession = s_createPerformanceHintSession(
        manager, &tid, 1, kTargetWorkDurationNs);
    if (performanceHintSession) {
      LOGI("Created ADPF performance hint session for render tid=%d", tid);
    }
  }

  void closePerformanceHintSessionLocked() {
    if (performanceHintSession && s_closePerformanceHintSession) {
      s_closePerformanceHintSession(performanceHintSession);
      performanceHintSession = nullptr;
    }
  }

  void destroyInputReaderLocked() {
    if (!imageReader)
      return;

    if (s_imageReaderSetImageListener)
      s_imageReaderSetImageListener(imageReader, nullptr);
    if (device)
      vkDeviceWaitIdle(device);

    for (AImage *image : inFlightImages) {
      if (image)
        s_imageDelete(image);
    }
    inFlightImages.clear();
    clearAhbCacheLocked();

    if (s_imageReaderDelete)
      s_imageReaderDelete(imageReader);
    imageReader = nullptr;
    inputWindow = nullptr;
    inputWidth = 0;
    inputHeight = 0;
  }

  // stateMutex only protects ImageReader lifetime. renderMutex serializes
  // Vulkan state and settings without making canAcceptFrame() wait.
  std::mutex stateMutex;
  std::mutex renderMutex;
  std::atomic<bool> stopping{false};
  AImageReader *imageReader = nullptr;
  ANativeWindow *inputWindow = nullptr;
  std::vector<AImage *> inFlightImages;
  int inputWidth = 0;
  int inputHeight = 0;
  bool renderThreadConfigured = false;
  APerformanceHintSession *performanceHintSession = nullptr;

  bool isHdr = false;
  float displayMaxLuminance = 0.0f;
  float displayMinLuminance = 0.0f;
  float displayMaxAvgLuminance = 0.0f;
  bool hdrDataspaceSet = false;
  bool hdrScRgbOutput = false;
  int16_t streamHdrMetadata[12] = {};
  bool hasStreamHdrMetadata = false;
  int framePacing = 0;
  int vulkanFramePacing = 0; // 0: MAILBOX, 1: FIFO, 2: RAW, 3: SHARED, 5: IMMEDIATE
  int requestedFrameContextCount = 1;
  bool enableFsrUpscaling = false;
  bool enableLsfg = false;
  float lsfgFlowScale = 0.5f;
  bool lsfgPerformanceMode = true;
  int lsfgPresentationMode = VULKAN_PACING_FIFO;
  bool lsfgSwapchainTransferSupported = false;
  bool lsfgDisabledForSession = false;
  bool lsfgSeeded = false;
  uint64_t lsfgRealFrameCount = 0;
  uint64_t lsfgGeneratedFrameCount = 0;
  int64_t lsfgPreviousTimestampNs = 0;
  double lsfgSourceIntervalNs = 0.0;
  std::string lsfgShaderDir;
  moonlight::lsfg::FrameGenerator lsfgGenerator;
  int sharpeningMode = 0;
  float sharpeningStrength = 0.5f;
  bool enableColorPostProcessing = false;
  float colorSaturation = 1.0f;
  float colorVibrance = 0.0f;
  bool hdrColorLutDirty = true;
  bool needsSwapchainRecreation = false;
  int frameWidth = 0, frameHeight = 0;
  ANativeWindow *window = nullptr;

  VkInstance instance = VK_NULL_HANDLE;
  VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
  VkDevice device = VK_NULL_HANDLE;
  VkQueue graphicsQueue = VK_NULL_HANDLE;
  uint32_t graphicsQueueFamilyIndex = 0;
  VkSurfaceKHR surface = VK_NULL_HANDLE;
  VkSwapchainKHR swapchain = VK_NULL_HANDLE;
  std::vector<VkImage> swapchainImages;
  VkFormat swapchainImageFormat;
  VkExtent2D swapchainExtent;
  std::vector<VkImageView> swapchainImageViews;
  VkRenderPass renderPass = VK_NULL_HANDLE;
  VkPipelineLayout pipelineLayout = VK_NULL_HANDLE;
  VkPipeline graphicsPipeline = VK_NULL_HANDLE;
  std::unordered_map<uint32_t, VkPipeline> graphicsPipelineVariants;
  uint32_t activeGraphicsPipelineVariant = ~0u;
  std::vector<VkFramebuffer> swapchainFramebuffers;
  VkRenderPass lsfgRenderPass = VK_NULL_HANDLE;

  LsfgImportedImage lsfgInputs[2];
  LsfgImportedImage lsfgOutput;
  std::vector<LsfgPresentContext> lsfgPresentContexts;
  size_t lsfgNextPresentContext = 0;
  VkCommandPool commandPool = VK_NULL_HANDLE;
  std::vector<VkCommandBuffer> commandBuffers;

  std::vector<VkSemaphore> semaphoresImageAvailable; // Per frame context
  std::vector<VkSemaphore> semaphoresRenderFinished; // Per swapchain image
  std::vector<VkSemaphore> semaphoresDecoderReady;   // Per frame context
  std::vector<VkFence> fencesInFlight;               // Per frame context
  size_t currentFrame = 0;
  VkDescriptorSetLayout descriptorSetLayout = VK_NULL_HANDLE;
  VkDescriptorPool descriptorPool = VK_NULL_HANDLE;
  std::vector<VkDescriptorSet> descriptorSets;
  VkSampler sampler = VK_NULL_HANDLE;
  VkSamplerYcbcrConversion ycbcrConversion = VK_NULL_HANDLE;
  VkImage hdrColorLutImage = VK_NULL_HANDLE;
  VkDeviceMemory hdrColorLutMemory = VK_NULL_HANDLE;
  VkImageView hdrColorLutView = VK_NULL_HANDLE;
  VkSampler hdrColorLutSampler = VK_NULL_HANDLE;
  float hdrColorLutSaturation = 1.0f;
  float hdrColorLutVibrance = 0.0f;
  uint32_t hdrColorLutSize = 0;
  bool pipelineReady = false;
  uint64_t currentExternalFormat = 0;
  bool hasSync2 = false;
  bool hasSharedPresent = false;
  bool hasExternalSemaphoreFd = false;
  bool isSharedSwapchain = false; // True when using SHARED present mode
  bool driverUsesNarrowRange =
      false; // Set if driver ignores our full-range setting
  static constexpr uint64_t kDropLogIntervalNs = 1000000000ULL;
  uint32_t pendingDropLogCount = 0;
  uint64_t lastDropLogNs = 0;
  std::atomic<uint32_t> submittedFrameCount{0};
  std::atomic<uint32_t> droppedFrameCount{0};
  std::atomic<uint32_t> precheckContentionAdmitCount{0};
  std::atomic<uint32_t> precheckBusyDropCount{0};
  uint64_t gpuBusyDropCount = 0;
  uint64_t acquireDropCount = 0;
  uint64_t decoderFenceDropCount = 0;
  uint64_t presentFailureCount = 0;

  bool isRawMailboxLikeMode() const {
    return vulkanFramePacing == VULKAN_PACING_RAW_MAILBOX ||
           vulkanFramePacing == VULKAN_PACING_IMMEDIATE;
  }

  bool isColorAdjustmentActiveLocked() const {
    return enableColorPostProcessing &&
           (std::fabs(colorSaturation - 1.0f) > 0.0001f ||
            std::fabs(colorVibrance) > 0.0001f);
  }

  struct ShaderSpecializationData {
    int32_t enableFsr = 0;
    int32_t sharpeningMode = 0;
    int32_t colorPostProcessing = 0;
    int32_t isHdr = 0;
    int32_t hdrOutputMode = 0;
  };

  ShaderSpecializationData getShaderSpecializationLocked() const {
    ShaderSpecializationData data{};
    data.enableFsr = enableFsrUpscaling ? 1 : 0;
    data.sharpeningMode = sharpeningStrength > 0.001f ? sharpeningMode : 0;
    data.colorPostProcessing = isColorAdjustmentActiveLocked() ? 1 : 0;
    data.isHdr = isHdr ? 1 : 0;
    data.hdrOutputMode = isHdr && hdrScRgbOutput ? 1 : 0;
    return data;
  }

  static uint32_t getShaderVariantKey(const ShaderSpecializationData &data) {
    return (uint32_t)(data.enableFsr & 0x1) |
           ((uint32_t)(data.sharpeningMode & 0x3) << 1) |
           ((uint32_t)(data.colorPostProcessing & 0x1) << 3) |
           ((uint32_t)(data.isHdr & 0x1) << 4) |
           ((uint32_t)(data.hdrOutputMode & 0x1) << 5);
  }

  int getInputReaderMaxImagesLocked() const {
    int frameContexts = std::max(1, requestedFrameContextCount);

    if (enableLsfg) {
      // Generation and the two FIFO presents happen inside the callback. Keep
      // enough decoder elasticity for acquireLatestImageAsync() to coalesce a
      // frame that arrives during that work without stalling MediaCodec.
      return frameContexts + 3;
    }

    // RAW MAILBOX is the latest-frame path. Keep one spare decoder image so
    // acquireLatestImageAsync() can discard stale queued frames while the
    // renderer retains an image for each active frame context.
    if (isRawMailboxLikeMode()) {
      return std::max(2, frameContexts + 1);
    }

    // FIFO/regular MAILBOX prioritize smoothness and can tolerate one more
    // image of decoder elasticity.
    return frameContexts + 2;
  }

  // Track last bound image view per frame context. A single descriptor set is
  // not safe with multiple in-flight contexts because a later frame could
  // rewrite it while an earlier submit is still reading it.
  VkPresentModeKHR selectedPresentMode = VK_PRESENT_MODE_FIFO_KHR;
  std::vector<VkImageView> lastBoundViews;

  // OPTIMIZED: Pipeline cache — saves 50-200ms on pipeline creation after
  // first run. Persisted to disk so Adreno 740 can skip shader recompilation.
  VkPipelineCache pipelineCache = VK_NULL_HANDLE;
  std::string cacheDir;

  struct ShaderPushConstants {
    int32_t enableFsr = 0;
    int32_t sharpeningMode = 0;
    int32_t colorPostProcessing = 0;
    int32_t isHdr = 0;
    float inputWidth = 0.0f;
    float inputHeight = 0.0f;
    float outputWidth = 0.0f;
    float outputHeight = 0.0f;
    float sharpeningStrength = 0.0f;
    float saturation = 1.0f;
    float vibrance = 0.0f;
  };

  struct ImportedImage {
    VkImage image = VK_NULL_HANDLE;
    VkDeviceMemory memory = VK_NULL_HANDLE;
    VkImageView view = VK_NULL_HANDLE;
    AHardwareBuffer *buffer = nullptr;
  };

  // OPTIMIZED: O(1) LRU cache using unordered_map + std::list iterator map.
  // Critical fix: std::list::remove() is O(n) — with MediaCodec cycling ~8 AHBs
  // every frame that was causing a linear scan on every cache hit (every
  // frame). Now we store the iterator in a parallel map so both hit and
  // eviction are O(1).
  static constexpr size_t kAhbCacheMaxSize = 64;
  std::list<AHardwareBuffer *> ahbLruList; // front = most recently used
  std::unordered_map<AHardwareBuffer *, ImportedImage> ahbCache;
  std::unordered_map<AHardwareBuffer *, std::list<AHardwareBuffer *>::iterator>
      ahbLruIter;

  std::string getPipelineCachePath() {
    if (cacheDir.empty())
      return {};
    return cacheDir + "/vulkan_pipeline_cache.bin";
  }

  void loadPipelineCache() {
    if (!vkCreatePipelineCache)
      return;

    VkPipelineCacheCreateInfo cacheCreateInfo{};
    cacheCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_CACHE_CREATE_INFO;

    std::string path = getPipelineCachePath();
    std::vector<uint8_t> cacheData;
    if (!path.empty()) {
      FILE *f = fopen(path.c_str(), "rb");
      if (f) {
        fseek(f, 0, SEEK_END);
        long size = ftell(f);
        if (size > 0 && size < 16 * 1024 * 1024) { // Sanity: max 16MB
          cacheData.resize(size);
          fseek(f, 0, SEEK_SET);
          if (fread(cacheData.data(), 1, size, f) == (size_t)size) {
            cacheCreateInfo.initialDataSize = size;
            cacheCreateInfo.pInitialData = cacheData.data();
            LOGI("Loaded pipeline cache from disk: %ld bytes", size);
          }
        }
        fclose(f);
      }
    }

    VkResult res =
        vkCreatePipelineCache(device, &cacheCreateInfo, nullptr, &pipelineCache);
    if (res != VK_SUCCESS) {
      LOGW("Failed to create pipeline cache: %d", res);
      pipelineCache = VK_NULL_HANDLE;
    }
  }

  void savePipelineCache() {
    if (!vkGetPipelineCacheData || pipelineCache == VK_NULL_HANDLE)
      return;

    std::string path = getPipelineCachePath();
    if (path.empty())
      return;

    size_t dataSize = 0;
    vkGetPipelineCacheData(device, pipelineCache, &dataSize, nullptr);
    if (dataSize == 0 || dataSize > 16 * 1024 * 1024)
      return;

    std::vector<uint8_t> data(dataSize);
    VkResult res =
        vkGetPipelineCacheData(device, pipelineCache, &dataSize, data.data());
    if (res != VK_SUCCESS)
      return;

    FILE *f = fopen(path.c_str(), "wb");
    if (f) {
      fwrite(data.data(), 1, dataSize, f);
      fclose(f);
      LOGI("Saved pipeline cache to disk: %zu bytes", dataSize);
    }
  }

  void createInstance() {
    VkApplicationInfo appInfo{};
    appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    appInfo.pApplicationName = "Moonlight Odin Vulkan";
    appInfo.apiVersion = VK_API_VERSION_1_1;

    std::vector<const char *> extensions = {
        VK_KHR_SURFACE_EXTENSION_NAME, VK_KHR_ANDROID_SURFACE_EXTENSION_NAME};

    uint32_t extCount = 0;
    vkEnumerateInstanceExtensionProperties(nullptr, &extCount, nullptr);
    std::vector<VkExtensionProperties> availableExts(extCount);
    vkEnumerateInstanceExtensionProperties(nullptr, &extCount,
                                           availableExts.data());

    auto hasExt = [&](const char *name) {
      for (const auto &e : availableExts)
        if (strcmp(e.extensionName, name) == 0)
          return true;
      return false;
    };

    if (hasExt(VK_KHR_GET_PHYSICAL_DEVICE_PROPERTIES_2_EXTENSION_NAME))
      extensions.push_back(
          VK_KHR_GET_PHYSICAL_DEVICE_PROPERTIES_2_EXTENSION_NAME);
    if (hasExt(VK_KHR_EXTERNAL_MEMORY_CAPABILITIES_EXTENSION_NAME))
      extensions.push_back(VK_KHR_EXTERNAL_MEMORY_CAPABILITIES_EXTENSION_NAME);
    if (hasExt(VK_EXT_SWAPCHAIN_COLOR_SPACE_EXTENSION_NAME))
      extensions.push_back(VK_EXT_SWAPCHAIN_COLOR_SPACE_EXTENSION_NAME);

    VkInstanceCreateInfo createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    createInfo.pApplicationInfo = &appInfo;
    createInfo.enabledExtensionCount = static_cast<uint32_t>(extensions.size());
    createInfo.ppEnabledExtensionNames = extensions.data();

    VkResult result = vkCreateInstance(&createInfo, nullptr, &instance);
    if (result != VK_SUCCESS) {
      LOGE("Failed to create Vulkan instance: %d", result);
      instance = VK_NULL_HANDLE;
    }
  }

  bool pickPhysicalDevice() {
    uint32_t deviceCount = 0;
    if (vkEnumeratePhysicalDevices(instance, &deviceCount, nullptr) !=
            VK_SUCCESS ||
        deviceCount == 0) {
      LOGE("Failed to find GPUs with Vulkan support");
      return false;
    }
    std::vector<VkPhysicalDevice> devices(deviceCount);
    vkEnumeratePhysicalDevices(instance, &deviceCount, devices.data());
    physicalDevice = devices[0];
    return true;
  }

  uint32_t findQueueFamily() {
    uint32_t queueFamilyCount = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(physicalDevice, &queueFamilyCount,
                                             nullptr);
    std::vector<VkQueueFamilyProperties> queueFamilies(queueFamilyCount);
    vkGetPhysicalDeviceQueueFamilyProperties(physicalDevice, &queueFamilyCount,
                                             queueFamilies.data());
    for (uint32_t i = 0; i < queueFamilyCount; i++) {
      if (queueFamilies[i].queueFlags & VK_QUEUE_GRAPHICS_BIT)
        return i;
    }
    return 0;
  }

  void createLogicalDevice() {
    graphicsQueueFamilyIndex = findQueueFamily();
    float queuePriority = 1.0f;

    VkDeviceQueueCreateInfo queueCreateInfo{};
    queueCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
    queueCreateInfo.queueFamilyIndex = graphicsQueueFamilyIndex;
    queueCreateInfo.queueCount = 1;
    queueCreateInfo.pQueuePriorities = &queuePriority;

    std::vector<const char *> deviceExtensions = {
        VK_KHR_SWAPCHAIN_EXTENSION_NAME,
        VK_ANDROID_EXTERNAL_MEMORY_ANDROID_HARDWARE_BUFFER_EXTENSION_NAME,
        VK_KHR_SAMPLER_YCBCR_CONVERSION_EXTENSION_NAME,
        VK_KHR_GET_MEMORY_REQUIREMENTS_2_EXTENSION_NAME,
        VK_KHR_BIND_MEMORY_2_EXTENSION_NAME,
        VK_KHR_EXTERNAL_MEMORY_EXTENSION_NAME,
        VK_KHR_EXTERNAL_SEMAPHORE_EXTENSION_NAME,
        VK_KHR_EXTERNAL_SEMAPHORE_FD_EXTENSION_NAME,
        VK_KHR_MAINTENANCE1_EXTENSION_NAME,
        VK_EXT_SWAPCHAIN_COLOR_SPACE_EXTENSION_NAME,
        VK_EXT_HDR_METADATA_EXTENSION_NAME,
        VK_KHR_SYNCHRONIZATION_2_EXTENSION_NAME,
        VK_KHR_SHARED_PRESENTABLE_IMAGE_EXTENSION_NAME};

    uint32_t extCount = 0;
    vkEnumerateDeviceExtensionProperties(physicalDevice, nullptr, &extCount,
                                         nullptr);
    std::vector<VkExtensionProperties> availableExts(extCount);
    vkEnumerateDeviceExtensionProperties(physicalDevice, nullptr, &extCount,
                                         availableExts.data());

    std::vector<const char *> finalExtensions;
    bool hasYcbcr = false;
    bool hasExternalSemaphore = false;
    bool hasExternalSemaphoreFdExtension = false;
    for (const char *requested : deviceExtensions) {
      for (const auto &available : availableExts) {
        if (strcmp(requested, available.extensionName) == 0) {
          finalExtensions.push_back(requested);
          if (strcmp(requested,
                     VK_KHR_SAMPLER_YCBCR_CONVERSION_EXTENSION_NAME) == 0)
            hasYcbcr = true;
          if (strcmp(requested, VK_KHR_SYNCHRONIZATION_2_EXTENSION_NAME) == 0)
            hasSync2 = true;
          if (strcmp(requested,
                     VK_KHR_SHARED_PRESENTABLE_IMAGE_EXTENSION_NAME) == 0)
            hasSharedPresent = true;
          if (strcmp(requested,
                     VK_KHR_EXTERNAL_SEMAPHORE_EXTENSION_NAME) == 0)
            hasExternalSemaphore = true;
          if (strcmp(requested,
                     VK_KHR_EXTERNAL_SEMAPHORE_FD_EXTENSION_NAME) == 0)
            hasExternalSemaphoreFdExtension = true;
          break;
        }
      }
    }
    hasExternalSemaphoreFd =
        hasExternalSemaphore && hasExternalSemaphoreFdExtension;

    VkPhysicalDeviceSamplerYcbcrConversionFeatures ycbcrFeatures{};
    ycbcrFeatures.sType =
        VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SAMPLER_YCBCR_CONVERSION_FEATURES;
    ycbcrFeatures.samplerYcbcrConversion = VK_TRUE;

    VkDeviceCreateInfo createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
    createInfo.queueCreateInfoCount = 1;
    createInfo.pQueueCreateInfos = &queueCreateInfo;
    createInfo.enabledExtensionCount =
        static_cast<uint32_t>(finalExtensions.size());
    createInfo.ppEnabledExtensionNames = finalExtensions.data();
    if (hasYcbcr)
      createInfo.pNext = &ycbcrFeatures;

    VkResult result =
        vkCreateDevice(physicalDevice, &createInfo, nullptr, &device);
    if (result != VK_SUCCESS) {
      LOGE("Failed to create logical device: %d", result);
      device = VK_NULL_HANDLE;
    }
  }

  void createSurface() {
    if (!vkCreateAndroidSurfaceKHR)
      return;
    VkAndroidSurfaceCreateInfoKHR createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_ANDROID_SURFACE_CREATE_INFO_KHR;
    createInfo.window = window;
    vkCreateAndroidSurfaceKHR(instance, &createInfo, nullptr, &surface);
  }

  void createSwapchainResources() {
    createSwapchain();
    if (swapchain) {
      createRenderPass();
      createFramebuffers();
      createSyncObjects();
    }
  }

  void recreateSwapchain() {
    if (!surface)
      return;
    vkDeviceWaitIdle(device);
    destroySwapchainResources();
    createSwapchainResources();
  }

  void destroySwapchainResources() {
    destroyLsfgResourcesLocked();

    if (descriptorPool != VK_NULL_HANDLE) {
      vkDestroyDescriptorPool(device, descriptorPool, nullptr);
      descriptorPool = VK_NULL_HANDLE;
    }
    descriptorSets.clear();
    lastBoundViews.clear();
    destroyHdrColorLut();

    clearAhbCacheLocked();

    for (const auto &variant : graphicsPipelineVariants)
      vkDestroyPipeline(device, variant.second, nullptr);
    graphicsPipelineVariants.clear();
    graphicsPipeline = VK_NULL_HANDLE;
    activeGraphicsPipelineVariant = ~0u;
    if (pipelineLayout != VK_NULL_HANDLE) {
      vkDestroyPipelineLayout(device, pipelineLayout, nullptr);
      pipelineLayout = VK_NULL_HANDLE;
    }

    for (auto fb : swapchainFramebuffers)
      vkDestroyFramebuffer(device, fb, nullptr);
    swapchainFramebuffers.clear();

    if (renderPass != VK_NULL_HANDLE) {
      vkDestroyRenderPass(device, renderPass, nullptr);
      renderPass = VK_NULL_HANDLE;
    }
    if (descriptorSetLayout != VK_NULL_HANDLE) {
      vkDestroyDescriptorSetLayout(device, descriptorSetLayout, nullptr);
      descriptorSetLayout = VK_NULL_HANDLE;
    }
    if (sampler != VK_NULL_HANDLE) {
      vkDestroySampler(device, sampler, nullptr);
      sampler = VK_NULL_HANDLE;
    }
    if (ycbcrConversion != VK_NULL_HANDLE) {
      vkDestroySamplerYcbcrConversionKHR(device, ycbcrConversion, nullptr);
      ycbcrConversion = VK_NULL_HANDLE;
    }

    if (commandPool != VK_NULL_HANDLE) {
      vkDestroyCommandPool(device, commandPool, nullptr);
      commandPool = VK_NULL_HANDLE;
    }
    commandBuffers.clear();

    for (auto swView : swapchainImageViews)
      vkDestroyImageView(device, swView, nullptr);
    swapchainImageViews.clear();
    swapchainImages.clear();

    for (size_t i = 0; i < semaphoresImageAvailable.size(); i++) {
      vkDestroySemaphore(device, semaphoresImageAvailable[i], nullptr);
      vkDestroySemaphore(device, semaphoresDecoderReady[i], nullptr);
      vkDestroyFence(device, fencesInFlight[i], nullptr);
    }
    for (VkSemaphore semaphore : semaphoresRenderFinished)
      vkDestroySemaphore(device, semaphore, nullptr);
    semaphoresImageAvailable.clear();
    semaphoresRenderFinished.clear();
    semaphoresDecoderReady.clear();
    fencesInFlight.clear();

    if (swapchain != VK_NULL_HANDLE) {
      vkDestroySwapchainKHR(device, swapchain, nullptr);
      swapchain = VK_NULL_HANDLE;
      isSharedSwapchain = false;
    }

    pipelineReady = false;
    currentExternalFormat = 0;
    currentFrame = 0;
  }

  void destroyLsfgImportedImageLocked(LsfgImportedImage &image) {
    if (image.framebuffer != VK_NULL_HANDLE)
      vkDestroyFramebuffer(device, image.framebuffer, nullptr);
    if (image.view != VK_NULL_HANDLE)
      vkDestroyImageView(device, image.view, nullptr);
    if (image.image != VK_NULL_HANDLE)
      vkDestroyImage(device, image.image, nullptr);
    if (image.memory != VK_NULL_HANDLE)
      vkFreeMemory(device, image.memory, nullptr);
    image = {};
  }

  void destroyLsfgResourcesLocked() {
    if (device != VK_NULL_HANDLE)
      vkDeviceWaitIdle(device);
    destroyLsfgPresentContextsLocked();
    lsfgGenerator.destroy();
    destroyLsfgImportedImageLocked(lsfgInputs[0]);
    destroyLsfgImportedImageLocked(lsfgInputs[1]);
    destroyLsfgImportedImageLocked(lsfgOutput);
    if (lsfgRenderPass != VK_NULL_HANDLE) {
      vkDestroyRenderPass(device, lsfgRenderPass, nullptr);
      lsfgRenderPass = VK_NULL_HANDLE;
    }
    lsfgSeeded = false;
    lsfgRealFrameCount = 0;
    lsfgPreviousTimestampNs = 0;
    lsfgSourceIntervalNs = 0.0;
  }

  bool importLsfgImageLocked(AHardwareBuffer *buffer, bool framebuffer,
                             LsfgImportedImage *output) {
    if (!buffer || !output)
      return false;
    VkAndroidHardwareBufferFormatPropertiesANDROID formatProperties{};
    formatProperties.sType =
        VK_STRUCTURE_TYPE_ANDROID_HARDWARE_BUFFER_FORMAT_PROPERTIES_ANDROID;
    VkAndroidHardwareBufferPropertiesANDROID properties{};
    properties.sType =
        VK_STRUCTURE_TYPE_ANDROID_HARDWARE_BUFFER_PROPERTIES_ANDROID;
    properties.pNext = &formatProperties;
    if (vkGetAndroidHardwareBufferPropertiesANDROID(device, buffer,
                                                     &properties) != VK_SUCCESS)
      return false;
    if (formatProperties.format != swapchainImageFormat) {
      LOGE("LSFG AHB format mismatch: AHB=%d swapchain=%d",
           formatProperties.format, swapchainImageFormat);
      return false;
    }

    VkExternalMemoryImageCreateInfo external{};
    external.sType = VK_STRUCTURE_TYPE_EXTERNAL_MEMORY_IMAGE_CREATE_INFO;
    external.handleTypes =
        VK_EXTERNAL_MEMORY_HANDLE_TYPE_ANDROID_HARDWARE_BUFFER_BIT_ANDROID;
    VkImageCreateInfo imageInfo{};
    imageInfo.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
    imageInfo.pNext = &external;
    imageInfo.imageType = VK_IMAGE_TYPE_2D;
    imageInfo.format = swapchainImageFormat;
    imageInfo.extent = {swapchainExtent.width, swapchainExtent.height, 1};
    imageInfo.mipLevels = 1;
    imageInfo.arrayLayers = 1;
    imageInfo.samples = VK_SAMPLE_COUNT_1_BIT;
    imageInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
    imageInfo.usage = VK_IMAGE_USAGE_SAMPLED_BIT |
                      VK_IMAGE_USAGE_TRANSFER_SRC_BIT |
                      VK_IMAGE_USAGE_TRANSFER_DST_BIT |
                      VK_IMAGE_USAGE_STORAGE_BIT;
    if (framebuffer)
      imageInfo.usage |= VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
    imageInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
    if (vkCreateImage(device, &imageInfo, nullptr, &output->image) != VK_SUCCESS)
      return false;

    VkMemoryDedicatedAllocateInfo dedicated{};
    dedicated.sType = VK_STRUCTURE_TYPE_MEMORY_DEDICATED_ALLOCATE_INFO;
    dedicated.image = output->image;
    VkImportAndroidHardwareBufferInfoANDROID import{};
    import.sType =
        VK_STRUCTURE_TYPE_IMPORT_ANDROID_HARDWARE_BUFFER_INFO_ANDROID;
    import.pNext = &dedicated;
    import.buffer = buffer;
    VkMemoryAllocateInfo allocation{};
    allocation.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocation.pNext = &import;
    allocation.allocationSize = properties.allocationSize;
    allocation.memoryTypeIndex = findMemoryType(properties.memoryTypeBits, 0);
    if (vkAllocateMemory(device, &allocation, nullptr, &output->memory) !=
        VK_SUCCESS ||
        vkBindImageMemory(device, output->image, output->memory, 0) !=
            VK_SUCCESS) {
      destroyLsfgImportedImageLocked(*output);
      return false;
    }

    VkImageViewCreateInfo view{};
    view.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
    view.image = output->image;
    view.viewType = VK_IMAGE_VIEW_TYPE_2D;
    view.format = swapchainImageFormat;
    view.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    view.subresourceRange.levelCount = 1;
    view.subresourceRange.layerCount = 1;
    if (vkCreateImageView(device, &view, nullptr, &output->view) != VK_SUCCESS) {
      destroyLsfgImportedImageLocked(*output);
      return false;
    }
    output->buffer = buffer;
    if (framebuffer) {
      VkFramebufferCreateInfo info{};
      info.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
      info.renderPass = lsfgRenderPass;
      info.attachmentCount = 1;
      info.pAttachments = &output->view;
      info.width = swapchainExtent.width;
      info.height = swapchainExtent.height;
      info.layers = 1;
      if (vkCreateFramebuffer(device, &info, nullptr, &output->framebuffer) !=
          VK_SUCCESS) {
        destroyLsfgImportedImageLocked(*output);
        return false;
      }
    }
    return true;
  }

  bool ensureLsfgResourcesLocked() {
    if (!enableLsfg || lsfgDisabledForSession)
      return false;
    if (lsfgGenerator.ready())
      return true;
    if (lsfgShaderDir.empty() || swapchain == VK_NULL_HANDLE ||
        graphicsPipeline == VK_NULL_HANDLE || !vkCmdBlitImage ||
        !lsfgSwapchainTransferSupported) {
      return false;
    }

    VkAttachmentDescription attachment{};
    attachment.format = swapchainImageFormat;
    attachment.samples = VK_SAMPLE_COUNT_1_BIT;
    attachment.loadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
    attachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    attachment.initialLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    attachment.finalLayout = VK_IMAGE_LAYOUT_GENERAL;
    VkAttachmentReference reference{0, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL};
    VkSubpassDescription subpass{};
    subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
    subpass.colorAttachmentCount = 1;
    subpass.pColorAttachments = &reference;
    VkRenderPassCreateInfo renderPassInfo{};
    renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
    renderPassInfo.attachmentCount = 1;
    renderPassInfo.pAttachments = &attachment;
    renderPassInfo.subpassCount = 1;
    renderPassInfo.pSubpasses = &subpass;
    if (vkCreateRenderPass(device, &renderPassInfo, nullptr, &lsfgRenderPass) !=
        VK_SUCCESS)
      return false;

    VkPhysicalDeviceProperties deviceProperties{};
    vkGetPhysicalDeviceProperties(physicalDevice, &deviceProperties);
    const uint64_t deviceId =
        (static_cast<uint64_t>(deviceProperties.vendorID) << 32) |
        deviceProperties.deviceID;
    const float internalFlowScale = 1.0f / lsfgFlowScale;
    if (!lsfgGenerator.initialize(
            swapchainExtent.width, swapchainExtent.height,
            swapchainImageFormat, isHdr, deviceId, internalFlowScale,
            lsfgFlowScale, lsfgPerformanceMode, lsfgShaderDir) ||
        !importLsfgImageLocked(lsfgGenerator.input(0), true, &lsfgInputs[0]) ||
        !importLsfgImageLocked(lsfgGenerator.input(1), true, &lsfgInputs[1]) ||
        !importLsfgImageLocked(lsfgGenerator.output(), false, &lsfgOutput) ||
        !createLsfgPresentContextsLocked()) {
      LOGE("LSFG disabled for session: %s",
           lsfgGenerator.lastError().c_str());
      destroyLsfgResourcesLocked();
      lsfgDisabledForSession = true;
      return false;
    }
    LOGI("LSFG direct renderer ready; one generated frame per decoded pair");
    return true;
  }

  void createSwapchain() {
    uint32_t formatCount;
    vkGetPhysicalDeviceSurfaceFormatsKHR(physicalDevice, surface, &formatCount,
                                         nullptr);
    std::vector<VkSurfaceFormatKHR> surfaceFormats(formatCount);
    vkGetPhysicalDeviceSurfaceFormatsKHR(physicalDevice, surface, &formatCount,
                                         surfaceFormats.data());

    LOGI("Supported Surface Formats:");
    for (const auto &fmt : surfaceFormats)
      LOGI("  Format: %d, ColorSpace: %d", fmt.format, fmt.colorSpace);

    VkSurfaceFormatKHR selectedFormat = surfaceFormats[0];
    bool foundHdrColorSpace = false;
    hdrScRgbOutput = false;
    if (isHdr) {
      for (const auto &fmt : surfaceFormats) {
        if (fmt.format == VK_FORMAT_A2B10G10R10_UNORM_PACK32 &&
            fmt.colorSpace == VK_COLOR_SPACE_HDR10_ST2084_EXT) {
          selectedFormat = fmt;
          foundHdrColorSpace = true;
          break;
        }
      }
      if (!foundHdrColorSpace) {
        for (const auto &fmt : surfaceFormats) {
          if (fmt.colorSpace == VK_COLOR_SPACE_HDR10_ST2084_EXT) {
            selectedFormat = fmt;
            foundHdrColorSpace = true;
            break;
          }
        }
      }
      if (!foundHdrColorSpace) {
        // Qualcomm Android drivers commonly expose FP16 linear scRGB instead
        // of an HDR10/PQ swapchain. This is a lossless HDR presentation path:
        // the fragment shader converts BT.2020/PQ to absolute linear scRGB,
        // and SurfaceFlinger maps it to the physical HDR panel.
        for (const auto &fmt : surfaceFormats) {
          if (fmt.format == VK_FORMAT_R16G16B16A16_SFLOAT &&
              fmt.colorSpace == VK_COLOR_SPACE_EXTENDED_SRGB_LINEAR_EXT) {
            selectedFormat = fmt;
            hdrScRgbOutput = true;
            break;
          }
        }
      }
      if (!foundHdrColorSpace && !hdrScRgbOutput) {
        // Android 13 devices may support HDR composition without exposing an
        // HDR10 WSI color space. Prefer a 10-bit UNORM swapchain and let the
        // Java SurfaceControl layer apply the BT.2020/PQ dataspace. This keeps
        // Vulkan frame pacing and post-processing while avoiding 8-bit PQ
        // quantization.
        for (const auto &fmt : surfaceFormats) {
          if (fmt.format == VK_FORMAT_A2B10G10R10_UNORM_PACK32 &&
              fmt.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR) {
            selectedFormat = fmt;
            break;
          }
        }
      }
    } else {
      // LSFG's Android interop uses AHardwareBuffer RGBA images. Prefer an
      // exactly matching swapchain format so the existing final shader pass
      // can render to both targets without a color-space conversion.
      for (const auto &fmt : surfaceFormats) {
        if (fmt.format == VK_FORMAT_R8G8B8A8_UNORM) {
          selectedFormat = fmt;
          break;
        }
      }
      for (const auto &fmt : surfaceFormats) {
        if (selectedFormat.format == VK_FORMAT_R8G8B8A8_UNORM)
          break;
        if (fmt.format == VK_FORMAT_B8G8R8A8_UNORM ||
            fmt.format == VK_FORMAT_R8G8B8A8_SRGB ||
            fmt.format == VK_FORMAT_B8G8R8A8_SRGB) {
          selectedFormat = fmt;
          break;
        }
      }
    }

    swapchainImageFormat = selectedFormat.format;
    LOGI("Selected Swapchain Format: %d, ColorSpace: %d", selectedFormat.format,
         selectedFormat.colorSpace);

    // Set a dataspace that matches the selected Vulkan color space. Doing
    // this for both HDR and SDR before swapchain creation prevents a reused
    // Android BufferQueue from retaining the previous renderer's transfer
    // function during an HDR mode transition.
    if (s_setBuffersDataSpace) {
      const int32_t dataspace = isHdr
                                    ? (hdrScRgbOutput ? kDataspaceScRgbLinear
                                                      : kDataspaceBT2020_PQ)
                                    : kDataspaceSrgb;
      int32_t result = s_setBuffersDataSpace(window, dataspace);
      hdrDataspaceSet = isHdr && result == 0;
      LOGI("Set RGB dataspace %s: result=%d",
           isHdr ? (hdrScRgbOutput ? "SCRGB_LINEAR" : "BT2020_PQ")
                 : "SRGB",
           result);
    } else if (isHdr) {
      LOGI("ANativeWindow_setBuffersDataSpace is unavailable for HDR output");
    }

    if (isHdr && hdrScRgbOutput) {
      LOGI("HDR10/PQ WSI color space unavailable; using FP16 linear scRGB HDR "
           "output");
    } else if (isHdr && !foundHdrColorSpace && !hdrDataspaceSet) {
      LOGI("HDR10 WSI color space unavailable; using 10-bit Vulkan swapchain "
           "with Android BT.2020/PQ RGB dataspace");
    }

    swapchainExtent = {(uint32_t)ANativeWindow_getWidth(window),
                       (uint32_t)ANativeWindow_getHeight(window)};

    // OPTIMIZED: Present mode priority for lowest latency:
    //   1. MAILBOX     — always renders the latest frame, no tearing, no
    //   blocking.
    //                    GPU renders as fast as possible; only the newest image
    //                    is queued for presentation. Best absolute latency.
    //   2. IMMEDIATE   — no vsync at all; may tear but zero queue delay.
    //   3. FIFO        — guaranteed available, vsync-locked (higher latency).
    VkPresentModeKHR presentMode = VK_PRESENT_MODE_FIFO_KHR; // safe fallback
    uint32_t presentModeCount;
    vkGetPhysicalDeviceSurfacePresentModesKHR(physicalDevice, surface,
                                              &presentModeCount, nullptr);
    std::vector<VkPresentModeKHR> presentModes(presentModeCount);
    vkGetPhysicalDeviceSurfacePresentModesKHR(
        physicalDevice, surface, &presentModeCount, presentModes.data());

    // Log supported modes to verify IMMEDIATE support
    LOGI("Supported Present Modes (%u):", presentModeCount);
    for (const auto &mode : presentModes) {
      const char *name = "UNKNOWN";
      switch (mode) {
      case VK_PRESENT_MODE_IMMEDIATE_KHR:
        name = "IMMEDIATE";
        break;
      case VK_PRESENT_MODE_MAILBOX_KHR:
        name = "MAILBOX";
        break;
      case VK_PRESENT_MODE_FIFO_KHR:
        name = "FIFO";
        break;
      case VK_PRESENT_MODE_FIFO_RELAXED_KHR:
        name = "FIFO_RELAXED";
        break;
      case VK_PRESENT_MODE_SHARED_DEMAND_REFRESH_KHR:
        name = "SHARED_DEMAND_REFRESH";
        break;
      case VK_PRESENT_MODE_SHARED_CONTINUOUS_REFRESH_KHR:
        name = "SHARED_CONTINUOUS_REFRESH";
        break;
      default:
        break;
      }
      LOGI("  Mode: %d (%s)", mode, name);
    }

    // Check available modes
    bool foundMailbox = false, foundImmediate = false;
    bool foundSharedDemand = false;
    for (const auto &mode : presentModes) {
      if (mode == VK_PRESENT_MODE_IMMEDIATE_KHR)
        foundImmediate = true;
      if (mode == VK_PRESENT_MODE_MAILBOX_KHR)
        foundMailbox = true;
      if (mode == VK_PRESENT_MODE_SHARED_DEMAND_REFRESH_KHR)
        foundSharedDemand = true;
    }

    isSharedSwapchain = false;

    if ((enableLsfg && lsfgPresentationMode == VULKAN_PACING_FIFO) ||
        vulkanFramePacing == VULKAN_PACING_FIFO) { // Forced FIFO
      presentMode = VK_PRESENT_MODE_FIFO_KHR;
      selectedPresentMode = presentMode;
      LOGI("[LATENCY] FIFO (forced) — raw present");
    } else if (vulkanFramePacing == VULKAN_PACING_SHARED_DEMAND && foundSharedDemand &&
               hasSharedPresent) {
      // SHARED_DEMAND_REFRESH: Single shared image, no swapchain queue.
      // The display reads from the one image; we write to it and present.
      // Eliminates the 5-image buffer queue forced by Adreno 740 driver.
      // May tear if rendering overlaps display scanout — acceptable for
      // competitive gaming where absolute minimum latency matters.
      presentMode = VK_PRESENT_MODE_SHARED_DEMAND_REFRESH_KHR;
      selectedPresentMode = presentMode;
      isSharedSwapchain = true;
      LOGI("[LATENCY] SHARED_DEMAND_REFRESH — Single image, zero queue "
           "latency, may tear");
    } else if (vulkanFramePacing == VULKAN_PACING_RAW_MAILBOX && foundMailbox) {
      presentMode = VK_PRESENT_MODE_MAILBOX_KHR;
      selectedPresentMode = presentMode;
      LOGI("[LATENCY] RAW MAILBOX - raw present for absolute lowest lag");
    } else if (vulkanFramePacing == VULKAN_PACING_IMMEDIATE && foundImmediate) {
      presentMode = VK_PRESENT_MODE_IMMEDIATE_KHR;
      selectedPresentMode = presentMode;
      LOGI("[LATENCY] IMMEDIATE — RAW present, absolute lowest lag, may tear%s",
           enableLsfg && lsfgPresentationMode == VULKAN_PACING_IMMEDIATE
               ? " (LSFG unbuffered)" : "");
    } else if (foundMailbox) {
      presentMode = VK_PRESENT_MODE_MAILBOX_KHR;
      selectedPresentMode = presentMode;
      LOGI("[LATENCY] MAILBOX — raw present");
    } else {
      LOGI("[LATENCY] FIFO (fallback) — raw present");
    }

    LOGI("Selected Present Mode: %d (MAILBOX=1, IMMEDIATE=0, FIFO=2, "
         "SHARED_DEMAND=1000111000)",
         presentMode);

    VkSwapchainCreateInfoKHR createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
    createInfo.surface = surface;
    VkSurfaceCapabilitiesKHR capabilities;
    vkGetPhysicalDeviceSurfaceCapabilitiesKHR(physicalDevice, surface,
                                              &capabilities);

    // Image count based on present mode:
    //   SHARED: 1 image (the entire point — zero queue latency)
    //   RAW MAILBOX/IMMEDIATE: request 2 (driver may give more)
    //   FIFO/Paced MAILBOX: request 3 for smooth pacing
    if (isSharedSwapchain) {
      createInfo.minImageCount = 1;
    } else if (vulkanFramePacing == VULKAN_PACING_RAW_MAILBOX ||
               presentMode == VK_PRESENT_MODE_IMMEDIATE_KHR) {
      createInfo.minImageCount = 2;
    } else {
      createInfo.minImageCount = 3;
    }

    if (capabilities.maxImageCount > 0 &&
        createInfo.minImageCount > capabilities.maxImageCount) {
      createInfo.minImageCount = capabilities.maxImageCount;
    }
    if (createInfo.minImageCount < capabilities.minImageCount) {
      createInfo.minImageCount = capabilities.minImageCount;
    }
    createInfo.imageFormat = selectedFormat.format;
    createInfo.imageColorSpace = selectedFormat.colorSpace;
    createInfo.imageExtent = swapchainExtent;
    createInfo.imageArrayLayers = 1;
    createInfo.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
    lsfgSwapchainTransferSupported = enableLsfg &&
        (capabilities.supportedUsageFlags & VK_IMAGE_USAGE_TRANSFER_DST_BIT);
    if (lsfgSwapchainTransferSupported) {
      createInfo.imageUsage |= VK_IMAGE_USAGE_TRANSFER_DST_BIT;
    }
    createInfo.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
    // NOTE: On Android game streaming, SurfaceView handles orientation at
    // the window level so currentTransform is almost always IDENTITY.
    // Using IDENTITY here is safe — if the surface IS rotated, the compositor
    // handles it. Matching currentTransform would save ~0.5-2ms compositor
    // overhead but requires vertex shader rotation which adds complexity
    // for a case that rarely occurs in landscape game streaming.
    createInfo.preTransform = VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR;
    createInfo.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
    createInfo.presentMode = presentMode;
    createInfo.clipped = VK_TRUE;

    vkCreateSwapchainKHR(device, &createInfo, nullptr, &swapchain);

    uint32_t actualImageCount;
    vkGetSwapchainImagesKHR(device, swapchain, &actualImageCount, nullptr);

    VkSurfaceCapabilitiesKHR currentCapabilities;
    vkGetPhysicalDeviceSurfaceCapabilitiesKHR(physicalDevice, surface,
                                              &currentCapabilities);

    LOGI("Swapchain created with %u images (requested %u, driver min %u)",
         actualImageCount, createInfo.minImageCount,
         currentCapabilities.minImageCount);

    if (isHdr && hdrScRgbOutput) {
      LOGI("Skipping HDR10 mastering metadata for absolute-linear scRGB output");
    } else if (isHdr && vkSetHdrMetadataEXT) {
      if (hasStreamHdrMetadata) {
        applyStreamHdrMetadata();
        LOGI("HDR stream metadata reapplied to swapchain");
      } else {
        VkHdrMetadataEXT hdrMetadata{};
        hdrMetadata.sType = VK_STRUCTURE_TYPE_HDR_METADATA_EXT;
        // FIX: Use Rec. 2020 primaries (not P3 D65 which are slightly different).
        // These are the correct CIE 1931 xy chromaticity coordinates for BT.2020.
        // Previous values (0.708/0.292, 0.170/0.797, 0.131/0.046) were close but
        // slightly off — correct values from ITU-R BT.2020:
        hdrMetadata.displayPrimaryRed = {0.708f, 0.292f};   // BT.2020 R
        hdrMetadata.displayPrimaryGreen = {0.170f, 0.797f}; // BT.2020 G
        hdrMetadata.displayPrimaryBlue = {0.131f, 0.046f};  // BT.2020 B
        hdrMetadata.whitePoint = {0.3127f, 0.3290f};        // D65
        // Use the display's reported HDR capabilities. If the display doesn't
        // publish usable values, leave metadata unset until stream mastering
        // metadata arrives rather than inventing a 1000-nit display.
        if (displayMaxLuminance > 0.0f) {
          hdrMetadata.maxLuminance = displayMaxLuminance;
          hdrMetadata.minLuminance = displayMinLuminance;
          hdrMetadata.maxContentLightLevel = displayMaxLuminance;
          hdrMetadata.maxFrameAverageLightLevel =
              displayMaxAvgLuminance > 0.0f ? displayMaxAvgLuminance
                                           : displayMaxLuminance;
          vkSetHdrMetadataEXT(device, 1, &swapchain, &hdrMetadata);
          LOGI("HDR metadata set from display caps: maxL=%.0f nits, minL=%.4f",
               displayMaxLuminance, displayMinLuminance);
        } else {
          LOGI("Display did not report HDR luminance; waiting for stream metadata");
        }
      }
    }

    uint32_t imageCount;
    vkGetSwapchainImagesKHR(device, swapchain, &imageCount, nullptr);
    swapchainImages.resize(imageCount);
    vkGetSwapchainImagesKHR(device, swapchain, &imageCount,
                            swapchainImages.data());

    swapchainImageViews.resize(imageCount);
    for (size_t i = 0; i < imageCount; i++) {
      VkImageViewCreateInfo viewInfo{};
      viewInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
      viewInfo.image = swapchainImages[i];
      viewInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
      viewInfo.format = swapchainImageFormat;
      viewInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
      viewInfo.subresourceRange.levelCount = 1;
      viewInfo.subresourceRange.layerCount = 1;
      vkCreateImageView(device, &viewInfo, nullptr, &swapchainImageViews[i]);
    }
  }

  void createRenderPass() {
    VkAttachmentDescription colorAttachment{};
    colorAttachment.format = swapchainImageFormat;
    colorAttachment.samples = VK_SAMPLE_COUNT_1_BIT;
    // OPTIMIZED: DONT_CARE instead of CLEAR — the full-screen triangle writes
    // every pixel, so clearing is pure wasted bandwidth. On Adreno 740 (tile-
    // based), this skips both the DRAM→tile load AND the tile clear.
    // At 4K (3840×2160×4B = ~33MB), this saves significant bandwidth per frame.
    colorAttachment.loadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
    colorAttachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    colorAttachment.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    // SHARED swapchains use SHARED_PRESENT layout instead of PRESENT_SRC.
    colorAttachment.finalLayout = isSharedSwapchain
                                      ? VK_IMAGE_LAYOUT_SHARED_PRESENT_KHR
                                      : VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;

    VkAttachmentReference colorAttachmentRef{};
    colorAttachmentRef.attachment = 0;
    colorAttachmentRef.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

    VkSubpassDescription subpass{};
    subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
    subpass.colorAttachmentCount = 1;
    subpass.pColorAttachments = &colorAttachmentRef;

    // Explicit subpass dependency: tells the driver exactly when the render
    // pass needs the swapchain image, enabling better GPU work pipelining.
    // Without this, the implicit dependency uses TOP_OF_PIPE which can cause
    // the driver to insert overly conservative barriers.
    VkSubpassDependency dependency{};
    dependency.srcSubpass = VK_SUBPASS_EXTERNAL;
    dependency.dstSubpass = 0;
    dependency.srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
    dependency.srcAccessMask = 0;
    dependency.dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
    dependency.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;

    VkRenderPassCreateInfo renderPassInfo{};
    renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
    renderPassInfo.attachmentCount = 1;
    renderPassInfo.pAttachments = &colorAttachment;
    renderPassInfo.subpassCount = 1;
    renderPassInfo.pSubpasses = &subpass;
    renderPassInfo.dependencyCount = 1;
    renderPassInfo.pDependencies = &dependency;

    vkCreateRenderPass(device, &renderPassInfo, nullptr, &renderPass);
  }

  void ensurePipelineForExternalFormat(AHardwareBuffer *buffer) {
    VkAndroidHardwareBufferFormatPropertiesANDROID formatProps{};
    formatProps.sType =
        VK_STRUCTURE_TYPE_ANDROID_HARDWARE_BUFFER_FORMAT_PROPERTIES_ANDROID;
    VkAndroidHardwareBufferPropertiesANDROID props{};
    props.sType = VK_STRUCTURE_TYPE_ANDROID_HARDWARE_BUFFER_PROPERTIES_ANDROID;
    props.pNext = &formatProps;

    if (!vkGetAndroidHardwareBufferPropertiesANDROID)
      return;
    VkResult res =
        vkGetAndroidHardwareBufferPropertiesANDROID(device, buffer, &props);
    if (res != VK_SUCCESS)
      return;

    currentExternalFormat = formatProps.externalFormat;
    LOGI("Setting up pipeline for format=%d, externalFormat=0x%llx",
         formatProps.format, (unsigned long long)currentExternalFormat);

    if (formatProps.format == VK_FORMAT_UNDEFINED &&
        currentExternalFormat != 0) {
      VkExternalFormatANDROID extFmt{};
      extFmt.sType = VK_STRUCTURE_TYPE_EXTERNAL_FORMAT_ANDROID;
      extFmt.externalFormat = currentExternalFormat;

      VkSamplerYcbcrConversionCreateInfo convInfo{};
      convInfo.sType = VK_STRUCTURE_TYPE_SAMPLER_YCBCR_CONVERSION_CREATE_INFO;
      convInfo.pNext = &extFmt;
      convInfo.format = VK_FORMAT_UNDEFINED;

      // Log what the driver suggests so we can verify the stream format
      LOGI("Driver suggests: YCbCr model=%d, range=%d, xChroma=%d, yChroma=%d",
           formatProps.suggestedYcbcrModel, formatProps.suggestedYcbcrRange,
           formatProps.suggestedXChromaOffset,
           formatProps.suggestedYChromaOffset);

      if (isHdr) {
        // HDR10 video is always BT.2020 PQ with limited (narrow) YUV range
        // (10-bit: luma 64-940, chroma 64-960) per ITU-R BT.2100. Forcing
        // NARROW here is correct regardless of the driver suggestion; some
        // drivers (e.g. older Qualcomm) incorrectly advertise FULL range for
        // the AHB, which shifts the black level and makes PQ luminance look
        // washed out.
        convInfo.ycbcrModel = VK_SAMPLER_YCBCR_MODEL_CONVERSION_YCBCR_2020;
        convInfo.ycbcrRange = VK_SAMPLER_YCBCR_RANGE_ITU_NARROW;
        if (formatProps.suggestedYcbcrModel !=
            VK_SAMPLER_YCBCR_MODEL_CONVERSION_YCBCR_2020) {
          LOGI("[WARN] Driver suggests model=%d but forcing BT.2020 for HDR "
               "stream",
               formatProps.suggestedYcbcrModel);
        }
        driverUsesNarrowRange = true;
        LOGI("HDR YCbCr: model=BT.2020(2), range=NARROW(1) (forced)");
      } else {
        convInfo.ycbcrModel = formatProps.suggestedYcbcrModel;
        convInfo.ycbcrRange = formatProps.suggestedYcbcrRange;
        LOGI("SDR YCbCr: model=%d, range=%d", formatProps.suggestedYcbcrModel,
             formatProps.suggestedYcbcrRange);
      }

      convInfo.components = formatProps.samplerYcbcrConversionComponents;
      convInfo.xChromaOffset = formatProps.suggestedXChromaOffset;
      convInfo.yChromaOffset = formatProps.suggestedYChromaOffset;
      // FIX: Use LINEAR chroma filter for higher quality chroma upsampling.
      // For 4:2:0 YCbCr (standard H.265/H.264), linear interpolation between
      // chroma samples produces correct colors at subpixel boundaries vs
      // NEAREST.
      convInfo.chromaFilter = VK_FILTER_LINEAR;
      convInfo.forceExplicitReconstruction = VK_FALSE;

      if (vkCreateSamplerYcbcrConversionKHR) {
        res = vkCreateSamplerYcbcrConversionKHR(device, &convInfo, nullptr,
                                                &ycbcrConversion);
        LOGI("YCbCr conversion created: result=%d, handle=0x%llx", res,
             (unsigned long long)ycbcrConversion);
      }
    }

    VkSamplerYcbcrConversionInfo samplerConvInfo{};
    VkSamplerCreateInfo samplerInfo{};
    samplerInfo.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
    samplerInfo.magFilter = VK_FILTER_LINEAR;
    samplerInfo.minFilter = VK_FILTER_LINEAR;
    samplerInfo.addressModeU = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
    samplerInfo.addressModeV = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
    samplerInfo.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
    samplerInfo.borderColor = VK_BORDER_COLOR_INT_OPAQUE_BLACK;
    if (ycbcrConversion != VK_NULL_HANDLE) {
      samplerConvInfo.sType = VK_STRUCTURE_TYPE_SAMPLER_YCBCR_CONVERSION_INFO;
      samplerConvInfo.conversion = ycbcrConversion;
      samplerInfo.pNext = &samplerConvInfo;
    }
    vkCreateSampler(device, &samplerInfo, nullptr, &sampler);
    LOGI("Sampler created: 0x%llx (ycbcr=0x%llx)",
         (unsigned long long)sampler, (unsigned long long)ycbcrConversion);

    createGraphicsPipeline();
    pipelineReady = (graphicsPipeline != VK_NULL_HANDLE);
    LOGI("Pipeline ready: %d", pipelineReady);
  }

  void createGraphicsPipeline() {
    if (!ensureHdrColorLut(isHdr && isColorAdjustmentActiveLocked())) {
      LOGE("Unable to create the HDR color LUT");
      return;
    }

    VkDescriptorSetLayoutBinding layoutBindings[2]{};
    layoutBindings[0].binding = 0;
    layoutBindings[0].descriptorType =
        VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    layoutBindings[0].descriptorCount = 1;
    layoutBindings[0].stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT;
    layoutBindings[0].pImmutableSamplers = &sampler; // Required for YCbCr

    layoutBindings[1].binding = 1;
    layoutBindings[1].descriptorType =
        VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    layoutBindings[1].descriptorCount = 1;
    layoutBindings[1].stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT;

    VkDescriptorSetLayoutCreateInfo layoutInfo{};
    layoutInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
    layoutInfo.bindingCount = 2;
    layoutInfo.pBindings = layoutBindings;
    vkCreateDescriptorSetLayout(device, &layoutInfo, nullptr,
                                &descriptorSetLayout);

    VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
    pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    pipelineLayoutInfo.setLayoutCount = 1;
    pipelineLayoutInfo.pSetLayouts = &descriptorSetLayout;
    VkPushConstantRange pushConstantRange{};
    pushConstantRange.stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT;
    pushConstantRange.offset = 0;
    pushConstantRange.size = sizeof(ShaderPushConstants);
    pipelineLayoutInfo.pushConstantRangeCount = 1;
    pipelineLayoutInfo.pPushConstantRanges = &pushConstantRange;
    vkCreatePipelineLayout(device, &pipelineLayoutInfo, nullptr,
                           &pipelineLayout);

    if (!ensureGraphicsPipelineVariantLocked())
      return;
    createDescriptorPool();
  }

  VkPipeline createGraphicsPipelineVariantLocked(
      const ShaderSpecializationData &specialization) {
    VkShaderModule vertModule = createShaderModule(vertCode, sizeof(vertCode));
    VkShaderModule fragModule = createShaderModule(fragCode, sizeof(fragCode));

    VkSpecializationMapEntry specializationEntries[5]{};
    specializationEntries[0] = {
        0, (uint32_t)offsetof(ShaderSpecializationData, enableFsr),
        sizeof(specialization.enableFsr)};
    specializationEntries[1] = {
        1, (uint32_t)offsetof(ShaderSpecializationData, sharpeningMode),
        sizeof(specialization.sharpeningMode)};
    specializationEntries[2] = {
        2, (uint32_t)offsetof(ShaderSpecializationData, colorPostProcessing),
        sizeof(specialization.colorPostProcessing)};
    specializationEntries[3] = {
        3, (uint32_t)offsetof(ShaderSpecializationData, isHdr),
        sizeof(specialization.isHdr)};
    specializationEntries[4] = {
        4, (uint32_t)offsetof(ShaderSpecializationData, hdrOutputMode),
        sizeof(specialization.hdrOutputMode)};
    VkSpecializationInfo specializationInfo{};
    specializationInfo.mapEntryCount = 5;
    specializationInfo.pMapEntries = specializationEntries;
    specializationInfo.dataSize = sizeof(specialization);
    specializationInfo.pData = &specialization;

    VkPipelineShaderStageCreateInfo shaderStages[2]{};
    shaderStages[0].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    shaderStages[0].stage = VK_SHADER_STAGE_VERTEX_BIT;
    shaderStages[0].module = vertModule;
    shaderStages[0].pName = "main";
    shaderStages[1].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    shaderStages[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT;
    shaderStages[1].module = fragModule;
    shaderStages[1].pName = "main";
    shaderStages[1].pSpecializationInfo = &specializationInfo;

    VkPipelineVertexInputStateCreateInfo vertexInputInfo{};
    vertexInputInfo.sType =
        VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;

    VkPipelineInputAssemblyStateCreateInfo inputAssembly{};
    inputAssembly.sType =
        VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
    inputAssembly.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;

    VkViewport viewport{
        0.0f, 0.0f, (float)swapchainExtent.width, (float)swapchainExtent.height,
        0.0f, 1.0f};
    VkRect2D scissor{{0, 0}, swapchainExtent};
    VkPipelineViewportStateCreateInfo viewportState{};
    viewportState.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
    viewportState.viewportCount = 1;
    viewportState.pViewports = &viewport;
    viewportState.scissorCount = 1;
    viewportState.pScissors = &scissor;

    VkPipelineRasterizationStateCreateInfo rasterizer{};
    rasterizer.sType =
        VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
    rasterizer.lineWidth = 1.0f;

    VkPipelineMultisampleStateCreateInfo multisampling{};
    multisampling.sType =
        VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
    multisampling.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;

    VkPipelineColorBlendAttachmentState colorBlendAttachment{};
    colorBlendAttachment.colorWriteMask =
        VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT |
        VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;
    VkPipelineColorBlendStateCreateInfo colorBlending{};
    colorBlending.sType =
        VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
    colorBlending.attachmentCount = 1;
    colorBlending.pAttachments = &colorBlendAttachment;

    VkGraphicsPipelineCreateInfo pipelineInfo{};
    pipelineInfo.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
    pipelineInfo.stageCount = 2;
    pipelineInfo.pStages = shaderStages;
    pipelineInfo.pVertexInputState = &vertexInputInfo;
    pipelineInfo.pInputAssemblyState = &inputAssembly;
    pipelineInfo.pViewportState = &viewportState;
    pipelineInfo.pRasterizationState = &rasterizer;
    pipelineInfo.pMultisampleState = &multisampling;
    pipelineInfo.pColorBlendState = &colorBlending;
    pipelineInfo.layout = pipelineLayout;
    pipelineInfo.renderPass = renderPass;
    pipelineInfo.subpass = 0;

    VkPipeline pipeline = VK_NULL_HANDLE;
    VkResult result = vkCreateGraphicsPipelines(
        device, pipelineCache, 1, &pipelineInfo, nullptr, &pipeline);
    vkDestroyShaderModule(device, vertModule, nullptr);
    vkDestroyShaderModule(device, fragModule, nullptr);
    if (result != VK_SUCCESS) {
      LOGE("Failed to create specialized graphics pipeline: %d", result);
      return VK_NULL_HANDLE;
    }

    return pipeline;
  }

  bool ensureGraphicsPipelineVariantLocked() {
    if (pipelineLayout == VK_NULL_HANDLE || renderPass == VK_NULL_HANDLE)
      return false;

    ShaderSpecializationData specialization =
        getShaderSpecializationLocked();
    uint32_t variantKey = getShaderVariantKey(specialization);
    if (graphicsPipeline != VK_NULL_HANDLE &&
        activeGraphicsPipelineVariant == variantKey) {
      return true;
    }

    auto existing = graphicsPipelineVariants.find(variantKey);
    if (existing != graphicsPipelineVariants.end()) {
      graphicsPipeline = existing->second;
    } else {
      graphicsPipeline =
          createGraphicsPipelineVariantLocked(specialization);
      if (graphicsPipeline == VK_NULL_HANDLE)
        return false;
      graphicsPipelineVariants.emplace(variantKey, graphicsPipeline);
    }
    activeGraphicsPipelineVariant = variantKey;
    LOGI("Using shader variant 0x%x: FSR=%d sharpen=%d color=%d HDR=%d output=%s",
         variantKey, specialization.enableFsr, specialization.sharpeningMode,
         specialization.colorPostProcessing, specialization.isHdr,
         specialization.hdrOutputMode == 1 ? "scRGB-linear" : "native");
    return true;
  }

  void createDescriptorPool() {
    size_t count = fencesInFlight.empty() ? 1 : fencesInFlight.size();

    VkDescriptorPoolSize poolSize{};
    poolSize.type = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    poolSize.descriptorCount = (uint32_t)count * 2;

    VkDescriptorPoolCreateInfo poolInfo{};
    poolInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
    poolInfo.poolSizeCount = 1;
    poolInfo.pPoolSizes = &poolSize;
    poolInfo.maxSets = (uint32_t)count;
    vkCreateDescriptorPool(device, &poolInfo, nullptr, &descriptorPool);

    std::vector<VkDescriptorSetLayout> layouts(count, descriptorSetLayout);
    descriptorSets.resize(count);
    lastBoundViews.assign(count, VK_NULL_HANDLE);

    VkDescriptorSetAllocateInfo allocInfo{};
    allocInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
    allocInfo.descriptorPool = descriptorPool;
    allocInfo.descriptorSetCount = (uint32_t)count;
    allocInfo.pSetLayouts = layouts.data();
    vkAllocateDescriptorSets(device, &allocInfo, descriptorSets.data());
    updateHdrColorLutDescriptors();
  }

  void createFramebuffers() {
    swapchainFramebuffers.resize(swapchainImageViews.size());
    for (size_t i = 0; i < swapchainImageViews.size(); i++) {
      VkFramebufferCreateInfo framebufferInfo{};
      framebufferInfo.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
      framebufferInfo.renderPass = renderPass;
      framebufferInfo.attachmentCount = 1;
      framebufferInfo.pAttachments = &swapchainImageViews[i];
      framebufferInfo.width = swapchainExtent.width;
      framebufferInfo.height = swapchainExtent.height;
      framebufferInfo.layers = 1;
      vkCreateFramebuffer(device, &framebufferInfo, nullptr,
                          &swapchainFramebuffers[i]);
    }

    VkCommandPoolCreateInfo poolInfo{};
    poolInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
    poolInfo.queueFamilyIndex = graphicsQueueFamilyIndex;
    // OPTIMIZED: TRANSIENT_BIT hints to the driver that command buffers are
    // short-lived and reset often — allows better memory allocation strategies.
    poolInfo.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT |
                     VK_COMMAND_POOL_CREATE_TRANSIENT_BIT;
    vkCreateCommandPool(device, &poolInfo, nullptr, &commandPool);

    size_t frameContextCount =
        isSharedSwapchain ? 1 : (size_t)requestedFrameContextCount;
    commandBuffers.resize(frameContextCount);
    VkCommandBufferAllocateInfo allocInfo{};
    allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    allocInfo.commandPool = commandPool;
    allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    allocInfo.commandBufferCount = (uint32_t)commandBuffers.size();
    vkAllocateCommandBuffers(device, &allocInfo, commandBuffers.data());
  }

  void createSyncObjects() {
    // Android may force a 5-image swapchain, but using all images as frame
    // contexts lets raw/IMMEDIATE modes build a deep GPU/compositor queue.
    // Keep this user-selectable between 1 and 2; unavailable frames are still
    // dropped instead of queued when all contexts are busy.
    size_t count = isSharedSwapchain ? 1 : (size_t)requestedFrameContextCount;
    semaphoresImageAvailable.resize(count);
    semaphoresDecoderReady.resize(count);
    fencesInFlight.resize(count);
    semaphoresRenderFinished.resize(swapchainImages.size());

    VkSemaphoreCreateInfo semaphoreInfo{};
    semaphoreInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;

    VkFenceCreateInfo fenceInfo{};
    fenceInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
    fenceInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;

    for (size_t i = 0; i < count; i++) {
      vkCreateSemaphore(device, &semaphoreInfo, nullptr,
                        &semaphoresImageAvailable[i]);
      vkCreateSemaphore(device, &semaphoreInfo, nullptr,
                        &semaphoresDecoderReady[i]);
      vkCreateFence(device, &fenceInfo, nullptr, &fencesInFlight[i]);
    }
    for (VkSemaphore &semaphore : semaphoresRenderFinished)
      vkCreateSemaphore(device, &semaphoreInfo, nullptr, &semaphore);
    currentFrame = 0;
    LOGI("Created %zu sync object sets (requested frame contexts: %d, "
         "swapchain images: %zu, per-image present semaphores: %zu)",
         count, requestedFrameContextCount, swapchainImages.size(),
         semaphoresRenderFinished.size());
  }

  void recoverFrameSyncObjects(size_t frameSlot) {
    if (frameSlot >= fencesInFlight.size())
      return;

    vkDestroySemaphore(device, semaphoresImageAvailable[frameSlot], nullptr);
    vkDestroySemaphore(device, semaphoresDecoderReady[frameSlot], nullptr);
    vkDestroyFence(device, fencesInFlight[frameSlot], nullptr);

    VkSemaphoreCreateInfo semaphoreInfo{};
    semaphoreInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;
    vkCreateSemaphore(device, &semaphoreInfo, nullptr,
                      &semaphoresImageAvailable[frameSlot]);
    vkCreateSemaphore(device, &semaphoreInfo, nullptr,
                      &semaphoresDecoderReady[frameSlot]);

    VkFenceCreateInfo fenceInfo{};
    fenceInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
    fenceInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;
    vkCreateFence(device, &fenceInfo, nullptr, &fencesInFlight[frameSlot]);
    needsSwapchainRecreation = true;
  }

  ImportedImage importAHardwareBuffer(AHardwareBuffer *buffer) {
    // O(1) cache lookup using iterator map. Previously used std::list::remove()
    // which is O(n) — this was the main hitch source every frame.
    auto it = ahbCache.find(buffer);
    if (it != ahbCache.end()) {
      // O(1) move-to-front: splice the stored iterator to list front
      ahbLruList.splice(ahbLruList.begin(), ahbLruList, ahbLruIter[buffer]);
      return it->second;
    }

    // Evict LRU entry if at capacity (MediaCodec pool is typically 8-16 AHBs).
    if (ahbLruList.size() >= kAhbCacheMaxSize) {
      AHardwareBuffer *oldest = ahbLruList.back();
      auto cacheIt = ahbCache.find(oldest);
      if (cacheIt != ahbCache.end()) {
        // Ensure GPU is done before releasing the memory backing this AHB.
        // A full device wait is safe here because eviction is rare (only when
        // MediaCodec pool exceeds 32 buffers, which never happens normally).
        vkDeviceWaitIdle(device);
        destroyImportedImage(cacheIt->second);
        ahbCache.erase(cacheIt);
        ahbLruIter.erase(oldest);
      }
      ahbLruList.pop_back();
    }
    AHardwareBuffer_Desc desc{};
    if (s_describe) {
      s_describe(buffer, &desc);
    } else {
      desc.width = frameWidth;
      desc.height = frameHeight;
      desc.layers = 1;
      desc.format = AHARDWAREBUFFER_FORMAT_R8G8B8A8_UNORM;
    }

    VkAndroidHardwareBufferFormatPropertiesANDROID formatProps{};
    formatProps.sType =
        VK_STRUCTURE_TYPE_ANDROID_HARDWARE_BUFFER_FORMAT_PROPERTIES_ANDROID;
    VkAndroidHardwareBufferPropertiesANDROID props{};
    props.sType = VK_STRUCTURE_TYPE_ANDROID_HARDWARE_BUFFER_PROPERTIES_ANDROID;
    props.pNext = &formatProps;

    if (!vkGetAndroidHardwareBufferPropertiesANDROID) {
      LOGE("vkGetAndroidHardwareBufferPropertiesANDROID not loaded");
      return {};
    }

    VkResult res =
        vkGetAndroidHardwareBufferPropertiesANDROID(device, buffer, &props);
    if (res != VK_SUCCESS) {
      LOGE("Failed to get AHB properties: %d", res);
      return {};
    }

    VkExternalMemoryImageCreateInfo externalCreateInfo{};
    externalCreateInfo.sType =
        VK_STRUCTURE_TYPE_EXTERNAL_MEMORY_IMAGE_CREATE_INFO;
    externalCreateInfo.handleTypes =
        VK_EXTERNAL_MEMORY_HANDLE_TYPE_ANDROID_HARDWARE_BUFFER_BIT_ANDROID;

    VkExternalFormatANDROID externalFormatInfo{};
    externalFormatInfo.sType = VK_STRUCTURE_TYPE_EXTERNAL_FORMAT_ANDROID;
    if (formatProps.format == VK_FORMAT_UNDEFINED) {
      LOGI("AHB format is UNDEFINED, using externalFormat=0x%llx",
           (unsigned long long)formatProps.externalFormat);
      externalFormatInfo.externalFormat = formatProps.externalFormat;
      externalCreateInfo.pNext = &externalFormatInfo;
    }

    VkImageCreateInfo imageInfo{};
    imageInfo.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
    imageInfo.pNext = &externalCreateInfo;
    imageInfo.imageType = VK_IMAGE_TYPE_2D;
    imageInfo.format = formatProps.format;
    imageInfo.extent.width = desc.width;
    imageInfo.extent.height = desc.height;
    imageInfo.extent.depth = 1;
    imageInfo.mipLevels = 1;
    imageInfo.arrayLayers = 1;
    imageInfo.samples = VK_SAMPLE_COUNT_1_BIT;
    imageInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
    imageInfo.usage = VK_IMAGE_USAGE_SAMPLED_BIT;
    imageInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
    imageInfo.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;

    VkImage image = VK_NULL_HANDLE;
    res = vkCreateImage(device, &imageInfo, nullptr, &image);
    if (res != VK_SUCCESS) {
      LOGE("Failed to create image: %d (format=%d, w=%u, h=%u)", res,
           formatProps.format, desc.width, desc.height);
      return {};
    }
    LOGI("Image created OK: 0x%llx (format=%d, %ux%u)",
         (unsigned long long)image, formatProps.format, desc.width,
         desc.height);

    VkImportAndroidHardwareBufferInfoANDROID importInfo{};
    importInfo.sType =
        VK_STRUCTURE_TYPE_IMPORT_ANDROID_HARDWARE_BUFFER_INFO_ANDROID;
    importInfo.buffer = buffer;

    VkMemoryDedicatedAllocateInfo dedicatedAllocInfo{};
    dedicatedAllocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_DEDICATED_ALLOCATE_INFO;
    dedicatedAllocInfo.image = image;
    dedicatedAllocInfo.pNext = &importInfo;

    VkMemoryAllocateInfo memAllocInfo{};
    memAllocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    memAllocInfo.allocationSize = props.allocationSize;
    memAllocInfo.memoryTypeIndex = findMemoryType(props.memoryTypeBits, 0);
    memAllocInfo.pNext = &dedicatedAllocInfo;

    VkDeviceMemory memory = VK_NULL_HANDLE;
    res = vkAllocateMemory(device, &memAllocInfo, nullptr, &memory);
    if (res != VK_SUCCESS) {
      LOGE("Failed to allocate memory: %d (size: %llu)", res,
           (unsigned long long)props.allocationSize);
      vkDestroyImage(device, image, nullptr);
      return {};
    }

    LOGI("Calling bind: image=0x%llx, memory=0x%llx", (unsigned long long)image,
         (unsigned long long)memory);
    if (vkBindImageMemory2KHR) {
      VkBindImageMemoryInfoKHR bindInfo{};
      bindInfo.sType = VK_STRUCTURE_TYPE_BIND_IMAGE_MEMORY_INFO_KHR;
      bindInfo.image = image;
      bindInfo.memory = memory;
      bindInfo.memoryOffset = 0;
      res = vkBindImageMemory2KHR(device, 1, &bindInfo);
    } else if (vkBindImageMemory) {
      res = vkBindImageMemory(device, image, memory, 0);
    } else {
      LOGE("No bind memory function available!");
      vkFreeMemory(device, memory, nullptr);
      vkDestroyImage(device, image, nullptr);
      return {};
    }

    if (res != VK_SUCCESS) {
      LOGE("Failed to bind image memory: %d", res);
      vkFreeMemory(device, memory, nullptr);
      vkDestroyImage(device, image, nullptr);
      return {};
    }

    LOGI("Creating view for format %d, externalFormat 0x%llx",
         formatProps.format, (unsigned long long)formatProps.externalFormat);

    VkImageViewCreateInfo viewInfo{};
    viewInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
    viewInfo.image = image;
    viewInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
    viewInfo.format = formatProps.format;

    VkSamplerYcbcrConversionInfo conversionInfo{};
    if (viewInfo.format == VK_FORMAT_UNDEFINED &&
        ycbcrConversion != VK_NULL_HANDLE) {
      conversionInfo.sType = VK_STRUCTURE_TYPE_SAMPLER_YCBCR_CONVERSION_INFO;
      conversionInfo.conversion = ycbcrConversion;
      viewInfo.pNext = &conversionInfo;
    }

    viewInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    viewInfo.subresourceRange.levelCount = 1;
    viewInfo.subresourceRange.layerCount = 1;

    VkImageView view = VK_NULL_HANDLE;
    if (vkCreateImageView) {
      res = vkCreateImageView(device, &viewInfo, nullptr, &view);
    } else {
      LOGE("vkCreateImageView is NULL!");
      res = VK_ERROR_INITIALIZATION_FAILED;
    }

    if (res != VK_SUCCESS) {
      LOGE("Failed to create image view: %d", res);
      vkFreeMemory(device, memory, nullptr);
      vkDestroyImage(device, image, nullptr);
      return {};
    }

    AHardwareBuffer *retainedBuffer = nullptr;
    if (s_acquireHardwareBuffer) {
      s_acquireHardwareBuffer(buffer);
      retainedBuffer = buffer;
    }
    ImportedImage imported = {image, memory, view, retainedBuffer};
    ahbLruList.push_front(buffer);
    ahbLruIter[buffer] = ahbLruList.begin();
    ahbCache[buffer] = imported;
    return imported;
  }

  void destroyImportedImage(ImportedImage imported) {
    if (imported.view != VK_NULL_HANDLE)
      vkDestroyImageView(device, imported.view, nullptr);
    if (imported.image != VK_NULL_HANDLE)
      vkDestroyImage(device, imported.image, nullptr);
    if (imported.memory != VK_NULL_HANDLE)
      vkFreeMemory(device, imported.memory, nullptr);
    if (imported.buffer && s_releaseHardwareBuffer)
      s_releaseHardwareBuffer(imported.buffer);
  }

  void clearAhbCacheLocked() {
    if (ahbCache.empty())
      return;

    size_t releasedCount = ahbCache.size();
    for (auto &pair : ahbCache)
      destroyImportedImage(pair.second);
    ahbCache.clear();
    ahbLruList.clear();
    ahbLruIter.clear();

    // Descriptor sets are updated lazily. Reset the view cache so handles
    // reused by the next ImageReader generation can never skip that update.
    std::fill(lastBoundViews.begin(), lastBoundViews.end(), VK_NULL_HANDLE);
    LOGI("Released %zu stale imported AHardwareBuffers", releasedCount);
  }

  void updateDescriptorSet(VkDescriptorSet descriptorSet,
                           VkImageView imageView) {
    VkDescriptorImageInfo imageInfo{};
    imageInfo.imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
    imageInfo.imageView = imageView;
    imageInfo.sampler = VK_NULL_HANDLE; // Immutable sampler used in layout

    VkWriteDescriptorSet descriptorWrite{};
    descriptorWrite.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
    descriptorWrite.dstSet = descriptorSet;
    descriptorWrite.dstBinding = 0;
    descriptorWrite.dstArrayElement = 0;
    descriptorWrite.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    descriptorWrite.descriptorCount = 1;
    descriptorWrite.pImageInfo = &imageInfo;

    vkUpdateDescriptorSets(device, 1, &descriptorWrite, 0, nullptr);
  }

  void updateHdrColorLutDescriptors() {
    if (descriptorSets.empty() || hdrColorLutView == VK_NULL_HANDLE ||
        hdrColorLutSampler == VK_NULL_HANDLE)
      return;

    VkDescriptorImageInfo imageInfo{};
    imageInfo.imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
    imageInfo.imageView = hdrColorLutView;
    imageInfo.sampler = hdrColorLutSampler;

    std::vector<VkWriteDescriptorSet> writes(descriptorSets.size());
    for (size_t i = 0; i < descriptorSets.size(); i++) {
      writes[i].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
      writes[i].dstSet = descriptorSets[i];
      writes[i].dstBinding = 1;
      writes[i].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
      writes[i].descriptorCount = 1;
      writes[i].pImageInfo = &imageInfo;
    }
    vkUpdateDescriptorSets(device, (uint32_t)writes.size(), writes.data(), 0,
                           nullptr);
  }

  void destroyHdrColorLut() {
    if (hdrColorLutView != VK_NULL_HANDLE)
      vkDestroyImageView(device, hdrColorLutView, nullptr);
    if (hdrColorLutImage != VK_NULL_HANDLE)
      vkDestroyImage(device, hdrColorLutImage, nullptr);
    if (hdrColorLutMemory != VK_NULL_HANDLE)
      vkFreeMemory(device, hdrColorLutMemory, nullptr);
    if (hdrColorLutSampler != VK_NULL_HANDLE)
      vkDestroySampler(device, hdrColorLutSampler, nullptr);
    hdrColorLutView = VK_NULL_HANDLE;
    hdrColorLutImage = VK_NULL_HANDLE;
    hdrColorLutMemory = VK_NULL_HANDLE;
    hdrColorLutSampler = VK_NULL_HANDLE;
    hdrColorLutSize = 0;
    hdrColorLutDirty = true;
  }

  bool ensureHdrColorLut(bool tuned) {
    float targetSaturation = tuned ? colorSaturation : 1.0f;
    float targetVibrance = tuned ? colorVibrance : 0.0f;
    uint32_t targetSize = tuned ? 33u : 2u;
    if (hdrColorLutView != VK_NULL_HANDLE &&
        (!tuned ||
         (hdrColorLutSize == targetSize &&
          std::fabs(hdrColorLutSaturation - targetSaturation) < 0.0001f &&
          std::fabs(hdrColorLutVibrance - targetVibrance) < 0.0001f))) {
      hdrColorLutDirty = false;
      return true;
    }

    if (!vkGetPhysicalDeviceFormatProperties || !vkCreateBuffer ||
        !vkDestroyBuffer || !vkGetBufferMemoryRequirements ||
        !vkBindBufferMemory || !vkMapMemory || !vkUnmapMemory ||
        !vkCmdCopyBufferToImage || !vkQueueWaitIdle ||
        commandPool == VK_NULL_HANDLE) {
      LOGE("Required Vulkan LUT upload functions are unavailable");
      return false;
    }

    constexpr VkFormatFeatureFlags requiredFormatFeatures =
        VK_FORMAT_FEATURE_SAMPLED_IMAGE_BIT |
        VK_FORMAT_FEATURE_SAMPLED_IMAGE_FILTER_LINEAR_BIT;
    auto supportsLutFormat = [&](VkFormat format) {
      VkFormatProperties properties{};
      vkGetPhysicalDeviceFormatProperties(physicalDevice, format, &properties);
      return (properties.optimalTilingFeatures & requiredFormatFeatures) ==
             requiredFormatFeatures;
    };
    VkFormat lutFormat = VK_FORMAT_R16G16B16A16_SFLOAT;
    bool useHalfFloat = supportsLutFormat(lutFormat);
    if (!useHalfFloat) {
      lutFormat = VK_FORMAT_R8G8B8A8_UNORM;
      if (!supportsLutFormat(lutFormat)) {
        LOGE("No linearly-filterable 3D LUT format is supported");
        return false;
      }
      LOGW("RGBA16F 3D LUT unsupported; using RGBA8 fallback");
    }

    uint64_t buildStartNs = getMonotonicTimeNs();
    std::vector<float> lutValues =
        buildHdrColorLut(targetSize, targetSaturation, targetVibrance);
    std::vector<uint16_t> halfData;
    std::vector<uint8_t> unormData;
    const void *lutData = nullptr;
    VkDeviceSize dataSize = 0;
    if (useHalfFloat) {
      halfData.resize(lutValues.size());
      for (size_t i = 0; i < lutValues.size(); i++)
        halfData[i] = floatToHalf(lutValues[i]);
      lutData = halfData.data();
      dataSize = halfData.size() * sizeof(uint16_t);
    } else {
      unormData.resize(lutValues.size());
      for (size_t i = 0; i < lutValues.size(); i++) {
        unormData[i] = (uint8_t)std::lround(
            std::max(0.0f, std::min(lutValues[i], 1.0f)) * 255.0f);
      }
      lutData = unormData.data();
      dataSize = unormData.size();
    }

    if (hdrColorLutSampler == VK_NULL_HANDLE) {
      VkSamplerCreateInfo samplerInfo{};
      samplerInfo.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
      samplerInfo.magFilter = VK_FILTER_LINEAR;
      samplerInfo.minFilter = VK_FILTER_LINEAR;
      samplerInfo.mipmapMode = VK_SAMPLER_MIPMAP_MODE_NEAREST;
      samplerInfo.addressModeU = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
      samplerInfo.addressModeV = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
      samplerInfo.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
      samplerInfo.minLod = 0.0f;
      samplerInfo.maxLod = 0.0f;
      VkResult samplerResult =
          vkCreateSampler(device, &samplerInfo, nullptr, &hdrColorLutSampler);
      if (samplerResult != VK_SUCCESS) {
        LOGE("Failed to create HDR LUT sampler: %d", samplerResult);
        hdrColorLutSampler = VK_NULL_HANDLE;
        return false;
      }
    }

    VkBuffer stagingBuffer = VK_NULL_HANDLE;
    VkDeviceMemory stagingMemory = VK_NULL_HANDLE;
    VkImage newImage = VK_NULL_HANDLE;
    VkDeviceMemory newMemory = VK_NULL_HANDLE;
    VkImageView newView = VK_NULL_HANDLE;

    auto cleanupStaging = [&]() {
      if (stagingBuffer != VK_NULL_HANDLE)
        vkDestroyBuffer(device, stagingBuffer, nullptr);
      if (stagingMemory != VK_NULL_HANDLE)
        vkFreeMemory(device, stagingMemory, nullptr);
    };
    auto cleanupNewImage = [&]() {
      if (newView != VK_NULL_HANDLE)
        vkDestroyImageView(device, newView, nullptr);
      if (newImage != VK_NULL_HANDLE)
        vkDestroyImage(device, newImage, nullptr);
      if (newMemory != VK_NULL_HANDLE)
        vkFreeMemory(device, newMemory, nullptr);
    };

    VkBufferCreateInfo bufferInfo{};
    bufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    bufferInfo.size = dataSize;
    bufferInfo.usage = VK_BUFFER_USAGE_TRANSFER_SRC_BIT;
    bufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
    VkResult result =
        vkCreateBuffer(device, &bufferInfo, nullptr, &stagingBuffer);
    if (result != VK_SUCCESS) {
      LOGE("Failed to create HDR LUT staging buffer: %d", result);
      return false;
    }

    VkMemoryRequirements bufferRequirements{};
    vkGetBufferMemoryRequirements(device, stagingBuffer, &bufferRequirements);
    auto stagingType = findMemoryTypeIndex(
        bufferRequirements.memoryTypeBits,
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
            VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
    bool stagingIsCoherent = stagingType.has_value();
    if (!stagingType) {
      stagingType = findMemoryTypeIndex(bufferRequirements.memoryTypeBits,
                                        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT);
    }
    if (!stagingType) {
      LOGE("No host-visible memory type for HDR LUT upload");
      cleanupStaging();
      return false;
    }

    VkMemoryAllocateInfo stagingAllocInfo{};
    stagingAllocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    stagingAllocInfo.allocationSize = bufferRequirements.size;
    stagingAllocInfo.memoryTypeIndex = *stagingType;
    result =
        vkAllocateMemory(device, &stagingAllocInfo, nullptr, &stagingMemory);
    if (result != VK_SUCCESS ||
        vkBindBufferMemory(device, stagingBuffer, stagingMemory, 0) !=
            VK_SUCCESS) {
      LOGE("Failed to allocate HDR LUT staging memory: %d", result);
      cleanupStaging();
      return false;
    }

    void *mapped = nullptr;
    result = vkMapMemory(device, stagingMemory, 0, dataSize, 0, &mapped);
    if (result != VK_SUCCESS || !mapped) {
      LOGE("Failed to map HDR LUT staging memory: %d", result);
      cleanupStaging();
      return false;
    }
    std::memcpy(mapped, lutData, (size_t)dataSize);
    if (!stagingIsCoherent) {
      if (!vkFlushMappedMemoryRanges) {
        vkUnmapMemory(device, stagingMemory);
        cleanupStaging();
        LOGE("Non-coherent LUT memory cannot be flushed");
        return false;
      }
      VkMappedMemoryRange range{};
      range.sType = VK_STRUCTURE_TYPE_MAPPED_MEMORY_RANGE;
      range.memory = stagingMemory;
      range.offset = 0;
      range.size = VK_WHOLE_SIZE;
      result = vkFlushMappedMemoryRanges(device, 1, &range);
    }
    vkUnmapMemory(device, stagingMemory);
    if (result != VK_SUCCESS) {
      LOGE("Failed to flush HDR LUT staging memory: %d", result);
      cleanupStaging();
      return false;
    }

    VkImageCreateInfo imageInfo{};
    imageInfo.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
    imageInfo.imageType = VK_IMAGE_TYPE_3D;
    imageInfo.format = lutFormat;
    imageInfo.extent = {targetSize, targetSize, targetSize};
    imageInfo.mipLevels = 1;
    imageInfo.arrayLayers = 1;
    imageInfo.samples = VK_SAMPLE_COUNT_1_BIT;
    imageInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
    imageInfo.usage =
        VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_SAMPLED_BIT;
    imageInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
    imageInfo.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    result = vkCreateImage(device, &imageInfo, nullptr, &newImage);
    if (result != VK_SUCCESS) {
      LOGE("Failed to create HDR color LUT image: %d", result);
      cleanupStaging();
      return false;
    }

    VkMemoryRequirements imageRequirements{};
    vkGetImageMemoryRequirements(device, newImage, &imageRequirements);
    auto imageMemoryType = findMemoryTypeIndex(
        imageRequirements.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    if (!imageMemoryType)
      imageMemoryType = findMemoryTypeIndex(imageRequirements.memoryTypeBits, 0);
    if (!imageMemoryType) {
      LOGE("No memory type for HDR color LUT image");
      cleanupNewImage();
      cleanupStaging();
      return false;
    }

    VkMemoryAllocateInfo imageAllocInfo{};
    imageAllocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    imageAllocInfo.allocationSize = imageRequirements.size;
    imageAllocInfo.memoryTypeIndex = *imageMemoryType;
    result = vkAllocateMemory(device, &imageAllocInfo, nullptr, &newMemory);
    if (result != VK_SUCCESS ||
        vkBindImageMemory(device, newImage, newMemory, 0) != VK_SUCCESS) {
      LOGE("Failed to allocate HDR LUT image memory: %d", result);
      cleanupNewImage();
      cleanupStaging();
      return false;
    }

    VkImageViewCreateInfo viewInfo{};
    viewInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
    viewInfo.image = newImage;
    viewInfo.viewType = VK_IMAGE_VIEW_TYPE_3D;
    viewInfo.format = lutFormat;
    viewInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    viewInfo.subresourceRange.levelCount = 1;
    viewInfo.subresourceRange.layerCount = 1;
    result = vkCreateImageView(device, &viewInfo, nullptr, &newView);
    if (result != VK_SUCCESS) {
      LOGE("Failed to create HDR LUT image view: %d", result);
      cleanupNewImage();
      cleanupStaging();
      return false;
    }

    VkCommandBuffer uploadCommand = VK_NULL_HANDLE;
    VkCommandBufferAllocateInfo commandAllocInfo{};
    commandAllocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    commandAllocInfo.commandPool = commandPool;
    commandAllocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    commandAllocInfo.commandBufferCount = 1;
    result = vkAllocateCommandBuffers(device, &commandAllocInfo,
                                      &uploadCommand);
    if (result != VK_SUCCESS) {
      LOGE("Failed to allocate HDR LUT upload command: %d", result);
      cleanupNewImage();
      cleanupStaging();
      return false;
    }

    VkCommandBufferBeginInfo beginInfo{};
    beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    result = vkBeginCommandBuffer(uploadCommand, &beginInfo);
    if (result == VK_SUCCESS) {
      VkImageMemoryBarrier toTransfer{};
      toTransfer.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
      toTransfer.oldLayout = VK_IMAGE_LAYOUT_UNDEFINED;
      toTransfer.newLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
      toTransfer.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
      toTransfer.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
      toTransfer.image = newImage;
      toTransfer.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
      toTransfer.subresourceRange.levelCount = 1;
      toTransfer.subresourceRange.layerCount = 1;
      toTransfer.dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
      vkCmdPipelineBarrier(uploadCommand, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
                           VK_PIPELINE_STAGE_TRANSFER_BIT, 0, 0, nullptr, 0,
                           nullptr, 1, &toTransfer);

      VkBufferImageCopy copyRegion{};
      copyRegion.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
      copyRegion.imageSubresource.layerCount = 1;
      copyRegion.imageExtent = {targetSize, targetSize, targetSize};
      vkCmdCopyBufferToImage(uploadCommand, stagingBuffer, newImage,
                             VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1,
                             &copyRegion);

      VkImageMemoryBarrier toShaderRead{};
      toShaderRead.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
      toShaderRead.oldLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
      toShaderRead.newLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
      toShaderRead.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
      toShaderRead.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
      toShaderRead.image = newImage;
      toShaderRead.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
      toShaderRead.subresourceRange.levelCount = 1;
      toShaderRead.subresourceRange.layerCount = 1;
      toShaderRead.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
      toShaderRead.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;
      vkCmdPipelineBarrier(uploadCommand, VK_PIPELINE_STAGE_TRANSFER_BIT,
                           VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT, 0, 0, nullptr,
                           0, nullptr, 1, &toShaderRead);
      result = vkEndCommandBuffer(uploadCommand);
    }

    if (result == VK_SUCCESS) {
      VkSubmitInfo submitInfo{};
      submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
      submitInfo.commandBufferCount = 1;
      submitInfo.pCommandBuffers = &uploadCommand;
      result = vkQueueSubmit(graphicsQueue, 1, &submitInfo, VK_NULL_HANDLE);
      if (result == VK_SUCCESS)
        result = vkQueueWaitIdle(graphicsQueue);
    }
    vkFreeCommandBuffers(device, commandPool, 1, &uploadCommand);
    cleanupStaging();
    if (result != VK_SUCCESS) {
      LOGE("Failed to upload HDR color LUT: %d", result);
      cleanupNewImage();
      return false;
    }

    if (hdrColorLutView != VK_NULL_HANDLE)
      vkDestroyImageView(device, hdrColorLutView, nullptr);
    if (hdrColorLutImage != VK_NULL_HANDLE)
      vkDestroyImage(device, hdrColorLutImage, nullptr);
    if (hdrColorLutMemory != VK_NULL_HANDLE)
      vkFreeMemory(device, hdrColorLutMemory, nullptr);
    hdrColorLutImage = newImage;
    hdrColorLutMemory = newMemory;
    hdrColorLutView = newView;
    hdrColorLutSize = targetSize;
    hdrColorLutSaturation = targetSaturation;
    hdrColorLutVibrance = targetVibrance;
    hdrColorLutDirty = false;

    LOGI("Created persistent %u^3 HDR ICtCp LUT: saturation=%.2f "
         "vibrance=%.2f build=%.1fms",
         targetSize, targetSaturation, targetVibrance,
         (getMonotonicTimeNs() - buildStartNs) / 1000000.0);
    return true;
  }

  VkShaderModule createShaderModule(const uint32_t *code, size_t size) {
    VkShaderModuleCreateInfo createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
    createInfo.codeSize = size;
    createInfo.pCode = code;
    VkShaderModule module;
    vkCreateShaderModule(device, &createInfo, nullptr, &module);
    return module;
  }

  std::optional<uint32_t>
  findMemoryTypeIndex(uint32_t typeFilter,
                      VkMemoryPropertyFlags properties) const {
    VkPhysicalDeviceMemoryProperties memProperties;
    vkGetPhysicalDeviceMemoryProperties(physicalDevice, &memProperties);
    for (uint32_t i = 0; i < memProperties.memoryTypeCount; i++) {
      if ((typeFilter & (1 << i)) &&
          (memProperties.memoryTypes[i].propertyFlags & properties) ==
              properties)
        return std::optional<uint32_t>(i);
    }
    return std::nullopt;
  }

  uint32_t findMemoryType(uint32_t typeFilter,
                          VkMemoryPropertyFlags properties) {
    auto index = findMemoryTypeIndex(typeFilter, properties);
    if (index)
      return *index;
    LOGE("No compatible Vulkan memory type (filter=0x%x properties=0x%x)",
         typeFilter, properties);
    return 0;
  }

  void logDroppedFrame(const char *reason,
                       VkResult result = VK_SUCCESS) {
    pendingDropLogCount++;

    uint64_t nowNs = getMonotonicTimeNs();
    if (lastDropLogNs != 0 &&
        nowNs - lastDropLogNs < kDropLogIntervalNs) {
      return;
    }

    if (result == VK_SUCCESS) {
      LOGW("[PERF] Dropped %u Vulkan frames; latest=%s "
           "totals(gpuBusy=%llu acquire=%llu decoderFence=%llu presentFail=%llu)",
           pendingDropLogCount, reason,
           (unsigned long long)gpuBusyDropCount,
           (unsigned long long)acquireDropCount,
           (unsigned long long)decoderFenceDropCount,
           (unsigned long long)presentFailureCount);
    } else {
      LOGW("[PERF] Dropped %u Vulkan frames; latest=%s result=%d "
           "totals(gpuBusy=%llu acquire=%llu decoderFence=%llu presentFail=%llu)",
           pendingDropLogCount, reason, result,
           (unsigned long long)gpuBusyDropCount,
           (unsigned long long)acquireDropCount,
           (unsigned long long)decoderFenceDropCount,
           (unsigned long long)presentFailureCount);
    }
    pendingDropLogCount = 0;
    lastDropLogNs = nowNs;
  }
};

// ─── JNI Entry Points ────────────────────────────────────────────────────────

extern "C" JNIEXPORT jint JNICALL
Java_com_limelight_binding_video_LsfgRuntime_extractShadersNative(
    JNIEnv *env, jclass, jstring dll_path, jstring shader_directory) {
  if (!dll_path || !shader_directory)
    return moonlight::lsfg::EXTRACT_DLL_UNREADABLE;
  const char *dll = env->GetStringUTFChars(dll_path, nullptr);
  const char *directory = env->GetStringUTFChars(shader_directory, nullptr);
  int result = moonlight::lsfg::extractShaders(dll, directory);
  env->ReleaseStringUTFChars(shader_directory, directory);
  env->ReleaseStringUTFChars(dll_path, dll);
  return result;
}

extern "C" JNIEXPORT jboolean JNICALL
Java_com_limelight_binding_video_LsfgRuntime_hasCompleteShaderSetNative(
    JNIEnv *env, jclass, jstring shader_directory) {
  if (!shader_directory)
    return JNI_FALSE;
  const char *directory = env->GetStringUTFChars(shader_directory, nullptr);
  bool ready = moonlight::lsfg::hasCompleteShaderSet(directory, true) ||
               moonlight::lsfg::hasCompleteShaderSet(directory, false);
  env->ReleaseStringUTFChars(shader_directory, directory);
  return ready ? JNI_TRUE : JNI_FALSE;
}

extern "C" JNIEXPORT jlong JNICALL
Java_com_limelight_binding_video_NativeVulkanRenderer_initNative(
    JNIEnv *env, jobject thiz, jobject activity, jboolean hdr_active,
    jint vulkan_pacing, jint frame_context_count, jboolean fsr_upscaling,
    jint sharpening_mode, jfloat sharpening_strength,
    jboolean color_post_processing, jint hdr_conversion_mode,
    jfloat saturation, jfloat vibrance, jstring cache_dir,
    jboolean enable_lsfg, jfloat lsfg_flow_scale,
    jboolean lsfg_performance_mode, jint lsfg_presentation_mode,
    jstring lsfg_shader_directory) {
  VulkanRenderer *renderer = new VulkanRenderer();
  if (cache_dir) {
    const char *dir = env->GetStringUTFChars(cache_dir, nullptr);
    renderer->setCacheDir(dir);
    env->ReleaseStringUTFChars(cache_dir, dir);
  }
  renderer->init(hdr_active);
  if (!renderer->isReady()) {
    delete renderer;
    return 0;
  }
  renderer->setFrameContextCount(frame_context_count);
  if (lsfg_shader_directory) {
    const char *directory =
        env->GetStringUTFChars(lsfg_shader_directory, nullptr);
    renderer->setLsfg(enable_lsfg, lsfg_flow_scale,
                      lsfg_performance_mode, lsfg_presentation_mode, directory);
    env->ReleaseStringUTFChars(lsfg_shader_directory, directory);
  } else {
    renderer->setLsfg(false, 0.0f, true, VULKAN_PACING_FIFO, nullptr);
  }
  renderer->setVulkanFramePacing(vulkan_pacing);
  renderer->setFsrUpscaling(fsr_upscaling);
  renderer->setPostProcessing(sharpening_mode, sharpening_strength,
                              color_post_processing, hdr_conversion_mode,
                              saturation, vibrance);
  return reinterpret_cast<jlong>(renderer);
}

extern "C" JNIEXPORT jboolean JNICALL
Java_com_limelight_binding_video_NativeVulkanRenderer_isReadyNative(
    JNIEnv *env, jobject thiz, jlong handle) {
  VulkanRenderer *renderer = reinterpret_cast<VulkanRenderer *>(handle);
  return renderer && renderer->isReady();
}

extern "C" JNIEXPORT jboolean JNICALL
Java_com_limelight_binding_video_NativeVulkanRenderer_canAcceptFrameNative(
    JNIEnv *env, jobject thiz, jlong handle) {
  VulkanRenderer *renderer = reinterpret_cast<VulkanRenderer *>(handle);
  return renderer && renderer->canAcceptFrame();
}

extern "C" JNIEXPORT void JNICALL
Java_com_limelight_binding_video_NativeVulkanRenderer_setSurfaceNative(
    JNIEnv *env, jobject thiz, jlong handle, jobject surface) {
  VulkanRenderer *renderer = reinterpret_cast<VulkanRenderer *>(handle);
  if (renderer) {
    ANativeWindow *window =
        surface ? ANativeWindow_fromSurface(env, surface) : nullptr;
    renderer->setWindow(window);
  }
}

extern "C" JNIEXPORT void JNICALL
Java_com_limelight_binding_video_NativeVulkanRenderer_updateVideoSizeNative(
    JNIEnv *env, jobject thiz, jlong handle, jint width, jint height) {
  VulkanRenderer *renderer = reinterpret_cast<VulkanRenderer *>(handle);
  if (renderer)
    renderer->updateVideoSize(width, height);
}

extern "C" JNIEXPORT jobject JNICALL
Java_com_limelight_binding_video_NativeVulkanRenderer_getInputSurfaceNative(
    JNIEnv *env, jobject thiz, jlong handle, jint width, jint height) {
  VulkanRenderer *renderer = reinterpret_cast<VulkanRenderer *>(handle);
  return renderer ? renderer->getInputSurface(env, width, height) : nullptr;
}

extern "C" JNIEXPORT void JNICALL
Java_com_limelight_binding_video_NativeVulkanRenderer_destroyNative(
    JNIEnv *env, jobject thiz, jlong handle) {
  VulkanRenderer *renderer = reinterpret_cast<VulkanRenderer *>(handle);
  if (renderer)
    delete renderer;
}

extern "C" JNIEXPORT void JNICALL
Java_com_limelight_binding_video_NativeVulkanRenderer_setFramePacingNative(
    JNIEnv *env, jobject thiz, jlong handle, jint framePacing) {
  VulkanRenderer *renderer = reinterpret_cast<VulkanRenderer *>(handle);
  if (renderer)
    renderer->setFramePacing(framePacing);
}

extern "C" JNIEXPORT void JNICALL
Java_com_limelight_binding_video_NativeVulkanRenderer_setVulkanFramePacingNative(
    JNIEnv *env, jobject thiz, jlong handle, jint vulkanFramePacing) {
  VulkanRenderer *renderer = reinterpret_cast<VulkanRenderer *>(handle);
  if (renderer)
    renderer->setVulkanFramePacing(vulkanFramePacing);
}

extern "C" JNIEXPORT void JNICALL
Java_com_limelight_binding_video_NativeVulkanRenderer_setFsrUpscalingNative(
    JNIEnv *env, jobject thiz, jlong handle, jboolean enabled) {
  VulkanRenderer *renderer = reinterpret_cast<VulkanRenderer *>(handle);
  if (renderer)
    renderer->setFsrUpscaling(enabled);
}

extern "C" JNIEXPORT void JNICALL
Java_com_limelight_binding_video_NativeVulkanRenderer_setPostProcessingNative(
    JNIEnv *env, jobject thiz, jlong handle, jint sharpeningMode,
    jfloat sharpeningStrength, jboolean colorPostProcessing,
    jint hdrConversionMode,
    jfloat saturation, jfloat vibrance) {
  VulkanRenderer *renderer = reinterpret_cast<VulkanRenderer *>(handle);
  if (renderer) {
    renderer->setPostProcessing(sharpeningMode, sharpeningStrength,
                                colorPostProcessing, hdrConversionMode,
                                saturation, vibrance);
  }
}

extern "C" JNIEXPORT void JNICALL
Java_com_limelight_binding_video_NativeVulkanRenderer_setDisplayHdrCapabilitiesNative(
    JNIEnv *env, jobject thiz, jlong handle, jfloat maxLuminance,
    jfloat minLuminance, jfloat maxAvgLuminance) {
  VulkanRenderer *renderer = reinterpret_cast<VulkanRenderer *>(handle);
  if (renderer)
    renderer->setDisplayHdrCapabilities(maxLuminance, minLuminance,
                                        maxAvgLuminance);
}

extern "C" JNIEXPORT void JNICALL
Java_com_limelight_binding_video_NativeVulkanRenderer_updateHdrMetadataNative(
    JNIEnv *env, jobject thiz, jlong handle, jbyteArray metadata) {
  VulkanRenderer *renderer = reinterpret_cast<VulkanRenderer *>(handle);
  if (!renderer || !metadata)
    return;
  jsize len = env->GetArrayLength(metadata);
  if (len < 24)
    return; // 12 x int16_t = 24 bytes
  jbyte *bytes = env->GetByteArrayElements(metadata, nullptr);
  renderer->updateHdrMetadata(reinterpret_cast<const int16_t *>(bytes));
  env->ReleaseByteArrayElements(metadata, bytes, JNI_ABORT);
}

extern "C" JNIEXPORT jint JNICALL
Java_com_limelight_binding_video_NativeVulkanRenderer_drainSubmittedFrameCountNative(
    JNIEnv *env, jobject thiz, jlong handle) {
  VulkanRenderer *renderer = reinterpret_cast<VulkanRenderer *>(handle);
  return renderer ? renderer->drainSubmittedFrameCount() : 0;
}

extern "C" JNIEXPORT jint JNICALL
Java_com_limelight_binding_video_NativeVulkanRenderer_drainDroppedFrameCountNative(
    JNIEnv *env, jobject thiz, jlong handle) {
  VulkanRenderer *renderer = reinterpret_cast<VulkanRenderer *>(handle);
  return renderer ? renderer->drainDroppedFrameCount() : 0;
}
