# Application.mk for Moonlight

# Our minimum version is Android 5.0
APP_PLATFORM := android-21

# We support 16KB pages
APP_SUPPORT_FLEXIBLE_PAGE_SIZES := true
APP_STL := c++_shared

ifeq ($(APP_PERF),1)
APP_OPTIM := release
APP_CFLAGS += -O2 -DNDEBUG -ffunction-sections -fdata-sections
APP_CPPFLAGS += -O2 -DNDEBUG -ffunction-sections -fdata-sections
APP_LDFLAGS += -Wl,--gc-sections
endif
