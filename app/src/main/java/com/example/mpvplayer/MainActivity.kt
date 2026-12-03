package com.example.mpvplayer

import android.os.Bundle
import android.view.SurfaceHolder
import android.view.SurfaceView
import android.widget.Button
import androidx.appcompat.app.AppCompatActivity

class MainActivity : AppCompatActivity(), SurfaceHolder.Callback {

    private lateinit var surfaceView: SurfaceView
    private lateinit var btnPlay: Button
    private lateinit var btnPause: Button

    private var mpv: MPVLib? = null

    private val videoUrl = "https://commondatastorage.googleapis.com/gtv-videos-bucket/sample/BigBuckBunny.mp4"

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        setContentView(R.layout.activity_main)

        surfaceView = findViewById(R.id.surfaceView)
        btnPlay = findViewById(R.id.btnPlay)
        btnPause = findViewById(R.id.btnPause)

        surfaceView.holder.addCallback(this)

        btnPlay.setOnClickListener {
            mpv?.play(videoUrl)
        }
        btnPause.setOnClickListener {
            mpv?.pause()
        }
    }

    override fun surfaceCreated(holder: SurfaceHolder) {
        mpv = MPVLib(this)
        mpv?.attachSurface(holder.surface)
        mpv?.init()
    }

    override fun surfaceChanged(holder: SurfaceHolder, format: Int, width: Int, height: Int) {
    }

    override fun surfaceDestroyed(holder: SurfaceHolder) {
        mpv?.destroy()
        mpv = null
    }

    override fun onDestroy() {
        super.onDestroy()
        mpv?.destroy()
    }
}
