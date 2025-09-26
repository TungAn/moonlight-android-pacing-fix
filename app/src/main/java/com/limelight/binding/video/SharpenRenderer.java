package com.limelight.binding.video;

import android.graphics.SurfaceTexture;
import android.opengl.EGL14;
import android.opengl.EGLConfig;
import android.opengl.EGLContext;
import android.opengl.EGLDisplay;
import android.opengl.EGLSurface;
import android.opengl.GLES11Ext;
import android.opengl.GLES20;
import android.os.Build;
import android.os.Handler;
import android.os.HandlerThread;
import android.util.Log;
import android.view.Surface;

import java.nio.ByteBuffer;
import java.nio.ByteOrder;
import java.nio.FloatBuffer;
import java.util.concurrent.CountDownLatch;

class SharpenRenderer implements SurfaceTexture.OnFrameAvailableListener {
    private static final String TAG = "SharpenRenderer";
    private static final int EGL_RECORDABLE_ANDROID = 0x3142;

    private static final float[] FULL_RECTANGLE_COORDS = {
            -1.0f, -1.0f,
             1.0f, -1.0f,
            -1.0f,  1.0f,
             1.0f,  1.0f
    };

    private static final float[] FULL_RECTANGLE_TEX_COORDS = {
            0.0f, 0.0f,
            1.0f, 0.0f,
            0.0f, 1.0f,
            1.0f, 1.0f
    };

    private static final String VERTEX_SHADER =
            "attribute vec4 aPosition;\n" +
            "attribute vec2 aTexCoord;\n" +
            "uniform mat4 uTexMatrix;\n" +
            "varying vec2 vTexCoord;\n" +
            "void main() {\n" +
            "  gl_Position = aPosition;\n" +
            "  vec4 coord = vec4(aTexCoord, 0.0, 1.0);\n" +
            "  vTexCoord = (uTexMatrix * coord).xy;\n" +
            "}";

    private static final String FRAGMENT_SHADER =
            "#extension GL_OES_EGL_image_external : require\n" +
            "precision highp float;\n" +
            "uniform samplerExternalOES uTexture;\n" +
            "uniform float uSharpenAmount;\n" +
            "uniform vec2 uTexelStep;\n" +
            "uniform float uClampHigh;\n" +
            "uniform vec3 uLumaWeights;\n" +
            "uniform float uIsHdr;\n" +
            "const float PQ_M1 = 0.1593017578125;\n" +
            "const float PQ_M2 = 78.84375;\n" +
            "const float PQ_C1 = 0.8359375;\n" +
            "const float PQ_C2 = 18.8515625;\n" +
            "const float PQ_C3 = 18.6875;\n" +
            "const float PQ_MAX_NITS = 10000.0;\n" +
            "vec3 pqToLinear(vec3 v) {\n" +
            "  vec3 vp = pow(max(v, vec3(0.0)), vec3(1.0 / PQ_M2));\n" +
            "  vec3 num = max(vp - PQ_C1, vec3(0.0));\n" +
            "  vec3 denom = PQ_C2 - PQ_C3 * vp;\n" +
            "  vec3 res = pow(max(num / denom, vec3(0.0)), vec3(1.0 / PQ_M1));\n" +
            "  return res / PQ_MAX_NITS;\n" +
            "}\n" +
            "vec3 linearToPq(vec3 v) {\n" +
            "  vec3 scaled = clamp(v, 0.0, 1.0) * PQ_MAX_NITS;\n" +
            "  vec3 vp = pow(max(scaled, vec3(0.0)), vec3(PQ_M1));\n" +
            "  vec3 num = PQ_C1 + PQ_C2 * vp;\n" +
            "  vec3 denom = 1.0 + PQ_C3 * vp;\n" +
            "  return clamp(pow(num / denom, vec3(PQ_M2)), 0.0, 1.0);\n" +
            "}\n" +
            "varying vec2 vTexCoord;\n" +
            "void main() {\n" +
            "  vec3 center = texture2D(uTexture, vTexCoord).rgb;\n" +
            "  vec3 north = texture2D(uTexture, vTexCoord + vec2(0.0, uTexelStep.y)).rgb;\n" +
            "  vec3 south = texture2D(uTexture, vTexCoord - vec2(0.0, uTexelStep.y)).rgb;\n" +
            "  vec3 east = texture2D(uTexture, vTexCoord + vec2(uTexelStep.x, 0.0)).rgb;\n" +
            "  vec3 west = texture2D(uTexture, vTexCoord - vec2(uTexelStep.x, 0.0)).rgb;\n" +
            "  vec3 centerLin = mix(center, pqToLinear(center), vec3(uIsHdr));\n" +
            "  vec3 northLin = mix(north, pqToLinear(north), vec3(uIsHdr));\n" +
            "  vec3 southLin = mix(south, pqToLinear(south), vec3(uIsHdr));\n" +
            "  vec3 eastLin = mix(east, pqToLinear(east), vec3(uIsHdr));\n" +
            "  vec3 westLin = mix(west, pqToLinear(west), vec3(uIsHdr));\n" +
            "  float amount = clamp(uSharpenAmount, 0.0, 4.0);\n" +
            "  vec3 blur = (northLin + southLin + eastLin + westLin) * 0.25;\n" +
            "  float primary = min(amount, 1.0);\n" +
            "  float extra = max(amount - 1.0, 0.0);\n" +
            "  vec3 detail = centerLin - blur;\n" +
            "  float lumaDetail = dot(detail, uLumaWeights);\n" +
            "  vec3 baseSharpen = centerLin + lumaDetail * uLumaWeights;\n" +
            "  vec3 chromaResidual = detail - lumaDetail * uLumaWeights;\n" +
            "  vec3 amplified = clamp(baseSharpen + chromaResidual * extra, 0.0, uClampHigh);\n" +
            "  vec3 mixed = clamp(mix(centerLin, amplified, primary), 0.0, uClampHigh);\n" +
            "  vec3 encoded = mix(mixed, linearToPq(mixed), vec3(uIsHdr));\n" +
            "  gl_FragColor = vec4(encoded, 1.0);\n" +
            "}";

    private final HandlerThread glThread;
    private final Handler glHandler;

    private EGLDisplay eglDisplay;
    private EGLConfig eglConfig;
    private EGLContext eglContext;
    private EGLSurface eglSurface;

    private SurfaceTexture surfaceTexture;
    private Surface inputSurface;
    private int textureId;

    private FloatBuffer vertexBuffer;
    private FloatBuffer texBuffer;
    private final float[] texMatrix = new float[16];

    private int program;
    private int positionHandle;
    private int texCoordHandle;
    private int texMatrixHandle;
    private int textureHandle;
    private int sharpenHandle;
    private int texelStepHandle;
    private int clampHandle;
    private int lumaHandle;
    private int hdrFlagHandle;

    private volatile float sharpenAmount;
    private volatile boolean released;
    private int pendingWidth;
    private int pendingHeight;
    private float texelStepX;
    private float texelStepY;
    private volatile boolean hdrMode;
    private volatile float clampHigh = 1.0f;
    private volatile float userClamp = 1.0f;
    private volatile float radius = 1.0f;
    private volatile float lumaWeightR = 0.2126f;
    private volatile float lumaWeightG = 0.7152f;
    private volatile float lumaWeightB = 0.0722f;

    SharpenRenderer(Surface outputSurface, float initialSharpen) {
        sharpenAmount = initialSharpen;
        glThread = new HandlerThread("Video-Sharpen");
        glThread.start();
        glHandler = new Handler(glThread.getLooper());

        CountDownLatch initLatch = new CountDownLatch(1);
        glHandler.post(() -> {
            try {
                initEgl(outputSurface);
                initGlObjects();
            } finally {
                initLatch.countDown();
            }
        });

        awaitLatch(initLatch);
    }

    Surface getInputSurface() {
        return inputSurface;
    }

    void updateOutputSurface(Surface surface) {
        if (released) {
            return;
        }
        CountDownLatch latch = new CountDownLatch(1);
        glHandler.post(() -> {
            recreateWindowSurface(surface);
            latch.countDown();
        });
        awaitLatch(latch);
    }

    void setSharpenAmount(float amount) {
        sharpenAmount = Math.max(0f, Math.min(amount, 4.0f));
    }

    void setUserClamp(float clamp) {
        float safeClamp = Math.max(0.25f, Math.min(clamp, 16.0f));
        userClamp = safeClamp;
        updateClamp();
    }

    void setRadius(float radius) {
        this.radius = Math.max(0.25f, Math.min(radius, 4.0f));
    }

    void setHdrMode(boolean enabled) {
        hdrMode = enabled;
        updateClamp();
        if (hdrMode) {
            lumaWeightR = 0.2627f;
            lumaWeightG = 0.6780f;
            lumaWeightB = 0.0593f;
        }
        else {
            lumaWeightR = 0.2126f;
            lumaWeightG = 0.7152f;
            lumaWeightB = 0.0722f;
        }
    }

    private void updateClamp() {
        if (hdrMode) {
            clampHigh = Math.min(Math.max(userClamp * 8.0f, 1.0f), 16.0f);
        }
        else {
            clampHigh = userClamp;
        }
    }

    void setVideoSize(int width, int height) {
        if (released) {
            return;
        }
        CountDownLatch latch = new CountDownLatch(1);
        glHandler.post(() -> {
            pendingWidth = width;
            pendingHeight = height;
            applyVideoSize();
            latch.countDown();
        });
        awaitLatch(latch);
    }

    @Override
    public void onFrameAvailable(SurfaceTexture surfaceTexture) {
        if (released) {
            return;
        }
        drawFrame();
    }

    void release() {
        if (released) {
            return;
        }
        released = true;
        CountDownLatch latch = new CountDownLatch(1);
        glHandler.post(() -> {
            destroyGl();
            latch.countDown();
        });
        awaitLatch(latch);
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.JELLY_BEAN_MR2) {
            glThread.quitSafely();
        } else {
            glThread.quit();
        }
        try {
            glThread.join();
        } catch (InterruptedException e) {
            Thread.currentThread().interrupt();
        }
    }

    private void initEgl(Surface outputSurface) {
        eglDisplay = EGL14.eglGetDisplay(EGL14.EGL_DEFAULT_DISPLAY);
        if (eglDisplay == EGL14.EGL_NO_DISPLAY) {
            throw new RuntimeException("Unable to get EGL14 display");
        }
        int[] version = new int[2];
        if (!EGL14.eglInitialize(eglDisplay, version, 0, version, 1)) {
            throw new RuntimeException("eglInitialize failed");
        }

        int[] configAttributes = {
                EGL14.EGL_RED_SIZE, 8,
                EGL14.EGL_GREEN_SIZE, 8,
                EGL14.EGL_BLUE_SIZE, 8,
                EGL14.EGL_ALPHA_SIZE, 8,
                EGL14.EGL_RENDERABLE_TYPE, EGL14.EGL_OPENGL_ES2_BIT,
                EGL14.EGL_SURFACE_TYPE, EGL14.EGL_WINDOW_BIT,
                EGL_RECORDABLE_ANDROID, 1,
                EGL14.EGL_NONE
        };
        EGLConfig[] configs = new EGLConfig[1];
        int[] numConfigs = new int[1];
        if (!EGL14.eglChooseConfig(eglDisplay, configAttributes, 0, configs, 0, configs.length, numConfigs, 0) || numConfigs[0] <= 0) {
            throw new RuntimeException("eglChooseConfig failed");
        }
        eglConfig = configs[0];

        int[] contextAttributes = {
                EGL14.EGL_CONTEXT_CLIENT_VERSION, 2,
                EGL14.EGL_NONE
        };
        eglContext = EGL14.eglCreateContext(eglDisplay, eglConfig, EGL14.EGL_NO_CONTEXT, contextAttributes, 0);
        checkEglError("eglCreateContext");
        if (eglContext == null) {
            throw new RuntimeException("eglCreateContext returned null");
        }

        recreateWindowSurface(outputSurface);
    }

    private void recreateWindowSurface(Surface surface) {
        if (surface == null) {
            return;
        }
        if (eglSurface != null && eglSurface != EGL14.EGL_NO_SURFACE) {
            EGL14.eglMakeCurrent(eglDisplay, EGL14.EGL_NO_SURFACE, EGL14.EGL_NO_SURFACE, EGL14.EGL_NO_CONTEXT);
            EGL14.eglDestroySurface(eglDisplay, eglSurface);
        }
        int[] surfaceAttribs = {EGL14.EGL_NONE};
        eglSurface = EGL14.eglCreateWindowSurface(eglDisplay, eglConfig, surface, surfaceAttribs, 0);
        checkEglError("eglCreateWindowSurface");
        if (eglSurface == null) {
            throw new RuntimeException("eglCreateWindowSurface returned null");
        }
        if (!EGL14.eglMakeCurrent(eglDisplay, eglSurface, eglSurface, eglContext)) {
            throw new RuntimeException("eglMakeCurrent failed");
        }
    }

    private void initGlObjects() {
        vertexBuffer = ByteBuffer.allocateDirect(FULL_RECTANGLE_COORDS.length * 4)
                .order(ByteOrder.nativeOrder())
                .asFloatBuffer();
        vertexBuffer.put(FULL_RECTANGLE_COORDS).position(0);

        texBuffer = ByteBuffer.allocateDirect(FULL_RECTANGLE_TEX_COORDS.length * 4)
                .order(ByteOrder.nativeOrder())
                .asFloatBuffer();
        texBuffer.put(FULL_RECTANGLE_TEX_COORDS).position(0);

        program = createProgram(VERTEX_SHADER, FRAGMENT_SHADER);
        positionHandle = GLES20.glGetAttribLocation(program, "aPosition");
        texCoordHandle = GLES20.glGetAttribLocation(program, "aTexCoord");
        texMatrixHandle = GLES20.glGetUniformLocation(program, "uTexMatrix");
        sharpenHandle = GLES20.glGetUniformLocation(program, "uSharpenAmount");
        texelStepHandle = GLES20.glGetUniformLocation(program, "uTexelStep");
        textureHandle = GLES20.glGetUniformLocation(program, "uTexture");
        clampHandle = GLES20.glGetUniformLocation(program, "uClampHigh");
        lumaHandle = GLES20.glGetUniformLocation(program, "uLumaWeights");
        hdrFlagHandle = GLES20.glGetUniformLocation(program, "uIsHdr");

        int[] textures = new int[1];
        GLES20.glGenTextures(1, textures, 0);
        textureId = textures[0];
        GLES20.glBindTexture(GLES11Ext.GL_TEXTURE_EXTERNAL_OES, textureId);
        GLES20.glTexParameteri(GLES11Ext.GL_TEXTURE_EXTERNAL_OES, GLES20.GL_TEXTURE_MIN_FILTER, GLES20.GL_LINEAR);
        GLES20.glTexParameteri(GLES11Ext.GL_TEXTURE_EXTERNAL_OES, GLES20.GL_TEXTURE_MAG_FILTER, GLES20.GL_LINEAR);
        GLES20.glTexParameteri(GLES11Ext.GL_TEXTURE_EXTERNAL_OES, GLES20.GL_TEXTURE_WRAP_S, GLES20.GL_CLAMP_TO_EDGE);
        GLES20.glTexParameteri(GLES11Ext.GL_TEXTURE_EXTERNAL_OES, GLES20.GL_TEXTURE_WRAP_T, GLES20.GL_CLAMP_TO_EDGE);
        GLES20.glClearColor(0f, 0f, 0f, 1f);

        surfaceTexture = new SurfaceTexture(textureId);
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.LOLLIPOP) {
            surfaceTexture.setOnFrameAvailableListener(this, glHandler);
        }
        else {
            surfaceTexture.setOnFrameAvailableListener(this);
        }
        inputSurface = new Surface(surfaceTexture);

        applyVideoSize();
    }

    private void applyVideoSize() {
        if (surfaceTexture == null) {
            return;
        }
        int width = pendingWidth;
        int height = pendingHeight;
        if (width <= 0 || height <= 0) {
            return;
        }
        surfaceTexture.setDefaultBufferSize(width, height);
        texelStepX = width > 0 ? 1.0f / width : 0f;
        texelStepY = height > 0 ? 1.0f / height : 0f;
    }

    private void drawFrame() {
        if (eglSurface == null || eglSurface == EGL14.EGL_NO_SURFACE) {
            return;
        }
        if (!EGL14.eglMakeCurrent(eglDisplay, eglSurface, eglSurface, eglContext)) {
            return;
        }

        try {
            surfaceTexture.updateTexImage();
        } catch (RuntimeException e) {
            Log.e(TAG, "updateTexImage failed", e);
            return;
        }
        surfaceTexture.getTransformMatrix(texMatrix);

        int[] value = new int[1];
        EGL14.eglQuerySurface(eglDisplay, eglSurface, EGL14.EGL_WIDTH, value, 0);
        int surfaceWidth = value[0];
        EGL14.eglQuerySurface(eglDisplay, eglSurface, EGL14.EGL_HEIGHT, value, 0);
        int surfaceHeight = value[0];

        GLES20.glViewport(0, 0, surfaceWidth, surfaceHeight);
        GLES20.glClear(GLES20.GL_COLOR_BUFFER_BIT);

        GLES20.glUseProgram(program);

        vertexBuffer.position(0);
        GLES20.glEnableVertexAttribArray(positionHandle);
        GLES20.glVertexAttribPointer(positionHandle, 2, GLES20.GL_FLOAT, false, 0, vertexBuffer);

        texBuffer.position(0);
        GLES20.glEnableVertexAttribArray(texCoordHandle);
        GLES20.glVertexAttribPointer(texCoordHandle, 2, GLES20.GL_FLOAT, false, 0, texBuffer);

        GLES20.glUniformMatrix4fv(texMatrixHandle, 1, false, texMatrix, 0);
        GLES20.glUniform1f(sharpenHandle, sharpenAmount);
        float currentRadius = radius;
        GLES20.glUniform2f(texelStepHandle, texelStepX * currentRadius, texelStepY * currentRadius);
        if (textureHandle >= 0) {
            GLES20.glUniform1i(textureHandle, 0);
        }
        if (clampHandle >= 0) {
            GLES20.glUniform1f(clampHandle, clampHigh);
        }
        if (lumaHandle >= 0) {
            GLES20.glUniform3f(lumaHandle, lumaWeightR, lumaWeightG, lumaWeightB);
        }
        if (hdrFlagHandle >= 0) {
            GLES20.glUniform1f(hdrFlagHandle, hdrMode ? 1.0f : 0.0f);
        }

        GLES20.glActiveTexture(GLES20.GL_TEXTURE0);
        GLES20.glBindTexture(GLES11Ext.GL_TEXTURE_EXTERNAL_OES, textureId);

        GLES20.glDrawArrays(GLES20.GL_TRIANGLE_STRIP, 0, 4);
        checkGlError("glDrawArrays");

        GLES20.glDisableVertexAttribArray(positionHandle);
        GLES20.glDisableVertexAttribArray(texCoordHandle);

        if (!EGL14.eglSwapBuffers(eglDisplay, eglSurface)) {
            checkEglError("eglSwapBuffers");
        }
    }

    private static void checkGlError(String op) {
        int error = GLES20.glGetError();
        if (error != GLES20.GL_NO_ERROR) {
            Log.e(TAG, op + ": glError 0x" + Integer.toHexString(error));
        }
    }

    private void destroyGl() {
        if (eglDisplay == null) {
            return;
        }
        if (eglSurface != null && eglSurface != EGL14.EGL_NO_SURFACE) {
            EGL14.eglMakeCurrent(eglDisplay, eglSurface, eglSurface, eglContext);
        }
        if (textureId != 0) {
            int[] textures = {textureId};
            GLES20.glDeleteTextures(1, textures, 0);
            textureId = 0;
        }
        if (program != 0) {
            GLES20.glDeleteProgram(program);
            program = 0;
        }
        if (surfaceTexture != null) {
            surfaceTexture.setOnFrameAvailableListener(null);
            surfaceTexture.release();
            surfaceTexture = null;
        }
        if (inputSurface != null) {
            inputSurface.release();
            inputSurface = null;
        }
        if (eglSurface != null && eglSurface != EGL14.EGL_NO_SURFACE) {
            EGL14.eglDestroySurface(eglDisplay, eglSurface);
            eglSurface = null;
        }
        if (eglContext != null) {
            EGL14.eglDestroyContext(eglDisplay, eglContext);
            eglContext = null;
        }
        if (eglDisplay != null) {
            EGL14.eglTerminate(eglDisplay);
            eglDisplay = null;
        }
    }

    private static int createProgram(String vertexSource, String fragmentSource) {
        int vertexShader = loadShader(GLES20.GL_VERTEX_SHADER, vertexSource);
        int fragmentShader = loadShader(GLES20.GL_FRAGMENT_SHADER, fragmentSource);
        int program = GLES20.glCreateProgram();
        if (program == 0) {
            throw new RuntimeException("glCreateProgram failed");
        }
        GLES20.glAttachShader(program, vertexShader);
        GLES20.glAttachShader(program, fragmentShader);
        GLES20.glLinkProgram(program);
        int[] linkStatus = new int[1];
        GLES20.glGetProgramiv(program, GLES20.GL_LINK_STATUS, linkStatus, 0);
        if (linkStatus[0] != GLES20.GL_TRUE) {
            String info = GLES20.glGetProgramInfoLog(program);
            GLES20.glDeleteProgram(program);
            throw new RuntimeException("Program link failed: " + info);
        }
        GLES20.glDeleteShader(vertexShader);
        GLES20.glDeleteShader(fragmentShader);
        return program;
    }

    private static int loadShader(int shaderType, String source) {
        int shader = GLES20.glCreateShader(shaderType);
        if (shader == 0) {
            throw new RuntimeException("glCreateShader failed");
        }
        GLES20.glShaderSource(shader, source);
        GLES20.glCompileShader(shader);
        int[] compiled = new int[1];
        GLES20.glGetShaderiv(shader, GLES20.GL_COMPILE_STATUS, compiled, 0);
        if (compiled[0] == 0) {
            String info = GLES20.glGetShaderInfoLog(shader);
            GLES20.glDeleteShader(shader);
            throw new RuntimeException("Shader compile failed: " + info);
        }
        return shader;
    }

    private static void checkEglError(String msg) {
        int error;
        if ((error = EGL14.eglGetError()) != EGL14.EGL_SUCCESS) {
            Log.e(TAG, msg + ": EGL error: 0x" + Integer.toHexString(error));
        }
    }

    private static void awaitLatch(CountDownLatch latch) {
        try {
            latch.await();
        } catch (InterruptedException e) {
            Thread.currentThread().interrupt();
        }
    }
}
