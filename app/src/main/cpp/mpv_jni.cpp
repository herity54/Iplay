#include <jni.h>
#include <android/native_window_jni.h>
#include <android/log.h>
#include <string>
#include <mpv/client.h>

#define LOG_TAG "MPV_JNI"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

struct MpvContext {
    mpv_handle *mpv = nullptr;
    ANativeWindow *window = nullptr;
};

extern "C" {

JNIEXPORT jlong JNICALL
Java_com_example_mpvplayer_MPVLib_nativeInit(JNIEnv *env, jobject thiz) {
    auto *ctx = new MpvContext();
    ctx->mpv = mpv_create();
    if (!ctx->mpv) {
        LOGE("mpv_create failed");
        return 0;
    }

    mpv_set_option_string(ctx->mpv, "vo", "gpu");
    mpv_set_option_string(ctx->mpv, "hwdec", "mediacodec");
    mpv_set_option_string(ctx->mpv, "ao", "audiotrack");
    mpv_set_option_string(ctx->mpv, "gpu-context", "android");
    mpv_set_option_string(ctx->mpv, "opengl-es", "yes");

    if (mpv_initialize(ctx->mpv) < 0) {
        LOGE("mpv_initialize failed");
        return 0;
    }

    LOGI("mpv initialized");
    return reinterpret_cast<jlong>(ctx);
}

JNIEXPORT void JNICALL
Java_com_example_mpvplayer_MPVLib_nativeAttachSurface(JNIEnv *env, jobject thiz, jlong handle, jobject surface) {
    auto *ctx = reinterpret_cast<MpvContext*>(handle);
    if (!ctx || !ctx->mpv) return;

    if (ctx->window) {
        ANativeWindow_release(ctx->window);
        ctx->window = nullptr;
    }

    ctx->window = ANativeWindow_fromSurface(env, surface);
    int64_t wid = reinterpret_cast<int64_t>(ctx->window);
    mpv_set_property(ctx->mpv, "wid", MPV_FORMAT_INT64, &wid);
    LOGI("surface attached");
}

JNIEXPORT void JNICALL
Java_com_example_mpvplayer_MPVLib_nativePlay(JNIEnv *env, jobject thiz, jlong handle, jstring jurl) {
    auto *ctx = reinterpret_cast<MpvContext*>(handle);
    if (!ctx || !ctx->mpv) return;

    const char *url = env->GetStringUTFChars(jurl, nullptr);
    const char *cmd[] = {"loadfile", url, nullptr};
    mpv_command(ctx->mpv, cmd);
    mpv_set_property_string(ctx->mpv, "pause", "no");
    env->ReleaseStringUTFChars(jurl, url);
    LOGI("play: %s", url);
}

JNIEXPORT void JNICALL
Java_com_example_mpvplayer_MPVLib_nativePause(JNIEnv *env, jobject thiz, jlong handle) {
    auto *ctx = reinterpret_cast<MpvContext*>(handle);
    if (!ctx || !ctx->mpv) return;
    mpv_set_property_string(ctx->mpv, "pause", "yes");
}

JNIEXPORT void JNICALL
Java_com_example_mpvplayer_MPVLib_nativeDestroy(JNIEnv *env, jobject thiz, jlong handle) {
    auto *ctx = reinterpret_cast<MpvContext*>(handle);
    if (!ctx) return;
    if (ctx->mpv) {
        mpv_terminate_destroy(ctx->mpv);
    }
    if (ctx->window) {
        ANativeWindow_release(ctx->window);
    }
    delete ctx;
    LOGI("mpv destroyed");
}

}
