package com.limelight.binding.video;

import android.content.Context;
import android.net.Uri;

import java.io.File;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;

public final class LsfgRuntime {
    private static final long MAX_DLL_BYTES = 256L * 1024L * 1024L;
    private static final String SHADER_DIRECTORY = "lsfg-shaders";

    static {
        System.loadLibrary("native-renderer");
    }

    private LsfgRuntime() {
    }

    private static native int extractShadersNative(String dllPath, String shaderDirectory);
    private static native boolean hasCompleteShaderSetNative(String shaderDirectory);

    public static File getShaderDirectory(Context context) {
        return new File(context.getFilesDir(), SHADER_DIRECTORY);
    }

    public static boolean isInstalled(Context context) {
        File directory = getShaderDirectory(context);
        return directory.isDirectory() && hasCompleteShaderSetNative(directory.getAbsolutePath());
    }

    public static int importDll(Context context, Uri uri) throws IOException {
        File temporaryDll = new File(context.getCacheDir(), "lossless-scaling-import.tmp");
        File shaderDirectory = getShaderDirectory(context);
        if (!shaderDirectory.isDirectory() && !shaderDirectory.mkdirs()) {
            throw new IOException("Unable to create the private LSFG shader directory");
        }

        long copied = 0;
        try (InputStream input = context.getContentResolver().openInputStream(uri);
             FileOutputStream output = new FileOutputStream(temporaryDll, false)) {
            if (input == null) {
                throw new IOException("Unable to open the selected file");
            }
            byte[] buffer = new byte[128 * 1024];
            int count;
            while ((count = input.read(buffer)) != -1) {
                copied += count;
                if (copied > MAX_DLL_BYTES) {
                    throw new IOException("Selected DLL is unexpectedly large");
                }
                output.write(buffer, 0, count);
            }
        }

        try {
            return extractShadersNative(temporaryDll.getAbsolutePath(),
                    shaderDirectory.getAbsolutePath());
        } finally {
            // Keep only the shaders needed at runtime. Never retain the user's DLL.
            //noinspection ResultOfMethodCallIgnored
            temporaryDll.delete();
        }
    }
}
