package com.example.mpvplayer

import android.content.Context
import android.view.Surface

class MPVLib(context: Context) {

    companion object {
        init {
            System.loadLibrary("mpv_jni")
            System.loadLibrary("mpv")
        }
    }

    private var nativeHandle: Long = 0

    external fun nativeInit(): Long
    external fun nativeAttachSurface(handle: Long, surface: Surface)
    external fun nativePlay(handle: Long, url: String)
    external fun nativePause(handle: Long)
    external fun nativeDestroy(handle: Long)

    fun init() {
        nativeHandle = nativeInit()
    }

    fun attachSurface(surface: Surface) {
        if (nativeHandle != 0L) {
            nativeAttachSurface(nativeHandle, surface)
        }
    }

    fun play(url: String) {
        if (nativeHandle != 0L) {
            nativePlay(nativeHandle, url)
        }
    }

    fun pause() {
        if (nativeHandle != 0L) {
            nativePause(nativeHandle)
        }
    }

    fun destroy() {
        if (nativeHandle != 0L) {
            nativeDestroy(nativeHandle)
            nativeHandle = 0
        }
    }
}
