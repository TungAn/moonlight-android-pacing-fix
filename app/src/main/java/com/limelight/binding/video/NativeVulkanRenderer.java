package com.limelight.binding.video;

import android.app.Activity;
import android.os.Build;
import android.view.Surface;

import androidx.annotation.RequiresApi;

@RequiresApi(api = Build.VERSION_CODES.Q)
public class NativeVulkanRenderer {
    static {
        System.loadLibrary("native-renderer");
    }

    private native long initNative(Activity activity, boolean hdrActive, int vulkanFramePacing,
            int frameContextCount, boolean fsrUpscaling, int sharpeningMode, float sharpeningStrength,
            boolean colorPostProcessing, int hdrConversionMode, float saturation, float vibrance, String cacheDir,
            boolean enableLsfg, float lsfgFlowScale, boolean lsfgPerformanceMode, int lsfgPresentationMode,
            String lsfgShaderDirectory);

    private native void setSurfaceNative(long handle, Surface surface);

    private native Surface getInputSurfaceNative(long handle, int width, int height);

    private native boolean isReadyNative(long handle);

    private native boolean canAcceptFrameNative(long handle);

    private native void updateVideoSizeNative(long handle, int width, int height);

    private native void destroyNative(long handle);

    private native void setFramePacingNative(long handle, int framePacing);

    private native void setVulkanFramePacingNative(long handle, int vulkanFramePacing);

    private native void setDisplayHdrCapabilitiesNative(long handle, float maxLuminance,
            float minLuminance, float maxAvgLuminance);

    private native void setFsrUpscalingNative(long handle, boolean enabled);

    private native void setPostProcessingNative(long handle, int sharpeningMode, float sharpeningStrength,
            boolean colorPostProcessing, int hdrConversionMode, float saturation, float vibrance);

    private native void updateHdrMetadataNative(long handle, byte[] metadata);

    private native int drainSubmittedFrameCountNative(long handle);

    private native int drainDroppedFrameCountNative(long handle);

    private long nativeHandle;
    private Surface inputSurface;
    private Surface outputSurface;
    private int width;
    private int height;

    public NativeVulkanRenderer(Activity activity, Surface outputSurface, boolean hdrActive,
            int vulkanFramePacing, int frameContextCount, boolean fsrUpscaling,
            int sharpeningMode, float sharpeningStrength,
            boolean colorPostProcessing, int hdrConversionMode, float saturation, float vibrance,
            float displayMaxLuminance, float displayMinLuminance, float displayMaxAvgLuminance,
            boolean enableLsfg, float lsfgFlowScale, boolean lsfgPerformanceMode, int lsfgPresentationMode,
            String lsfgShaderDirectory) {
        this.outputSurface = outputSurface;

        nativeHandle = initNative(activity, hdrActive, vulkanFramePacing, frameContextCount, fsrUpscaling,
                sharpeningMode, sharpeningStrength, colorPostProcessing, hdrConversionMode, saturation, vibrance,
                activity.getCacheDir().getAbsolutePath(), enableLsfg, lsfgFlowScale,
                lsfgPerformanceMode, lsfgPresentationMode, lsfgShaderDirectory);
        if (nativeHandle != 0) {
            if (hdrActive) {
                setDisplayHdrCapabilitiesNative(nativeHandle, displayMaxLuminance,
                        displayMinLuminance, displayMaxAvgLuminance);
            }
            if (outputSurface != null) {
                setSurfaceNative(nativeHandle, outputSurface);
            }
        }
    }

    public synchronized void setFramePacing(int framePacing) {
        if (nativeHandle != 0) {
            setFramePacingNative(nativeHandle, framePacing);
        }
    }

    public synchronized void setVulkanFramePacing(int vulkanFramePacing) {
        if (nativeHandle != 0) {
            setVulkanFramePacingNative(nativeHandle, vulkanFramePacing);
        }
    }

    public synchronized void setDisplayHdrCapabilities(float maxLuminance,
            float minLuminance, float maxAvgLuminance) {
        if (nativeHandle != 0) {
            setDisplayHdrCapabilitiesNative(nativeHandle, maxLuminance,
                    minLuminance, maxAvgLuminance);
        }
    }

    public synchronized void setFsrUpscaling(boolean enabled) {
        if (nativeHandle != 0) {
            setFsrUpscalingNative(nativeHandle, enabled);
        }
    }

    public synchronized void setPostProcessing(int sharpeningMode, float sharpeningStrength,
            boolean colorPostProcessing, int hdrConversionMode, float saturation, float vibrance) {
        if (nativeHandle != 0) {
            setPostProcessingNative(nativeHandle, sharpeningMode, sharpeningStrength,
                    colorPostProcessing, hdrConversionMode, saturation, vibrance);
        }
    }

    public synchronized void updateHdrMetadata(byte[] metadata) {
        if (nativeHandle != 0 && metadata != null && metadata.length >= 24) {
            updateHdrMetadataNative(nativeHandle, metadata);
        }
    }

    public synchronized boolean isReady() {
        return nativeHandle != 0 && isReadyNative(nativeHandle);
    }

    public synchronized boolean canAcceptFrame() {
        return nativeHandle != 0 && canAcceptFrameNative(nativeHandle);
    }

    public synchronized Surface getInputSurface(int width, int height) {
        if (!isReady()) {
            return null;
        }

        if (inputSurface == null || this.width != width || this.height != height) {
            if (inputSurface != null) {
                inputSurface.release();
            }
            inputSurface = getInputSurfaceNative(nativeHandle, width, height);
            this.width = width;
            this.height = height;
        }
        return inputSurface;
    }

    public synchronized void updateVideoSize(int width, int height) {
        if (nativeHandle != 0) {
            updateVideoSizeNative(nativeHandle, width, height);
        }
    }

    public synchronized void updateOutputSurface(Surface surface) {
        if (outputSurface == surface) {
            return;
        }

        outputSurface = surface;
        if (nativeHandle != 0) {
            setSurfaceNative(nativeHandle, surface);
        }
    }

    public synchronized void release() {
        if (inputSurface != null) {
            inputSurface.release();
            inputSurface = null;
        }
        if (nativeHandle != 0) {
            destroyNative(nativeHandle);
            nativeHandle = 0;
        }
    }

    public synchronized int drainSubmittedFrameCount() {
        return nativeHandle != 0 ? drainSubmittedFrameCountNative(nativeHandle) : 0;
    }

    public synchronized int drainDroppedFrameCount() {
        return nativeHandle != 0 ? drainDroppedFrameCountNative(nativeHandle) : 0;
    }
}
