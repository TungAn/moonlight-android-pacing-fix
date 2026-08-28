LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)

LOCAL_MODULE := native-renderer

LSFG_FRAMEGEN_DIR := lsfg/third_party/framegen

LOCAL_SRC_FILES := NativeVulkanRenderer.cpp \
    lsfg/src/LsfgSupport.cpp \
    lsfg/third_party/volk.c \
    lsfg/third_party/pe-parse/src/buffer.cpp \
    lsfg/third_party/pe-parse/src/parse.cpp \
    lsfg/third_party/pe-parse/src/unicode_codecvt.cpp \
    $(patsubst $(LOCAL_PATH)/%,%,$(wildcard $(LOCAL_PATH)/$(LSFG_FRAMEGEN_DIR)/src/common/*.cpp)) \
    $(patsubst $(LOCAL_PATH)/%,%,$(wildcard $(LOCAL_PATH)/$(LSFG_FRAMEGEN_DIR)/src/core/*.cpp)) \
    $(patsubst $(LOCAL_PATH)/%,%,$(wildcard $(LOCAL_PATH)/$(LSFG_FRAMEGEN_DIR)/src/pool/*.cpp)) \
    $(patsubst $(LOCAL_PATH)/%,%,$(wildcard $(LOCAL_PATH)/$(LSFG_FRAMEGEN_DIR)/v3.1_src/*.cpp)) \
    $(patsubst $(LOCAL_PATH)/%,%,$(wildcard $(LOCAL_PATH)/$(LSFG_FRAMEGEN_DIR)/v3.1_src/shaders/*.cpp)) \
    $(patsubst $(LOCAL_PATH)/%,%,$(wildcard $(LOCAL_PATH)/$(LSFG_FRAMEGEN_DIR)/v3.1p_src/*.cpp)) \
    $(patsubst $(LOCAL_PATH)/%,%,$(wildcard $(LOCAL_PATH)/$(LSFG_FRAMEGEN_DIR)/v3.1p_src/shaders/*.cpp))

LOCAL_C_INCLUDES := \
    $(LOCAL_PATH)/lsfg/include \
    $(LOCAL_PATH)/lsfg/third_party \
    $(LOCAL_PATH)/lsfg/third_party/pe-parse/include \
    $(LOCAL_PATH)/$(LSFG_FRAMEGEN_DIR)/include \
    $(LOCAL_PATH)/$(LSFG_FRAMEGEN_DIR)/public \
    $(LOCAL_PATH)/$(LSFG_FRAMEGEN_DIR)/v3.1_include \
    $(LOCAL_PATH)/$(LSFG_FRAMEGEN_DIR)/v3.1p_include

LOCAL_CFLAGS += -DVK_NO_PROTOTYPES=1 -DVK_USE_PLATFORM_ANDROID_KHR
LOCAL_CPPFLAGS += -std=c++20
LOCAL_CPP_FEATURES := exceptions rtti

# Add Android windows and log. Native ImageReader symbols are loaded at runtime
# because the app-wide NDK platform remains API 21.
LOCAL_LDLIBS := -landroid -llog

# Add AHardwareBuffer
LOCAL_STATIC_LIBRARIES := cpufeatures
include $(BUILD_SHARED_LIBRARY)
