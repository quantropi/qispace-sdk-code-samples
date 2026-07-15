package com.example.demoqispaceapp

import android.app.Activity
import android.content.Intent
import android.os.Build
import android.os.Bundle
import android.widget.Button
import android.widget.TextView
import androidx.annotation.RequiresApi
import com.android.volley.Request
import com.android.volley.RequestQueue
import com.android.volley.Response
import com.android.volley.toolbox.JsonObjectRequest
import com.android.volley.toolbox.Volley
import org.json.JSONObject
import java.util.*
import com.example.demoqispaceapp.MainActivity

import android.util.Log
import android.graphics.Color

/*
 * This demo demonstrates the usage of TQRND API to generate some
 * true quantum random data without any seeds and displays it
 * Update variable rand_len to your desired length of entropy in bytes, default 32
*/


class tqrndActivity : Activity() {
    private val tQRND = tqrndKotlinWrapper()
    private var tqrndhandle: Long = 0L

    private val rand_len = 32

    private val random_str = ByteArray(size = rand_len)

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)

        setContentView(R.layout.tqrnd_layout)

        // Initialize UI elements
        val random_number_display = findViewById<TextView>(R.id.text_rand_display)
        var handle: Long = 0

        // BUTTON: Handles random number generation using tqrnd
        findViewById<Button>(R.id.button_get_rand).setOnClickListener()
        {
            handle = tQRND.tQrndInitJ(tqrndhandle)
            if (handle == 0L) {
                random_number_display.setTextColor(Color.parseColor("#F44336"))
                random_number_display.text = "tQrndInitJ() failed!\nAPI call return code is $handle"
            }

            var ret = tQRND.tQrndReadJ(handle, random_str, rand_len)
            if (ret != 0) {
                random_number_display.setTextColor(Color.parseColor("#F44336"))
                random_number_display.text = "tQrndReadJ() failed!\nAPI call return code is $ret"
            }

            random_number_display.setTextColor(Color.parseColor("#4CAF50"))
            random_number_display.text = byteArrayToString(random_str)
        }

        // BUTTON: back to landing page
        findViewById<Button>(R.id.button_tqrnd_back).setOnClickListener()
        {
            val tqrndToLanding = Intent(this, MainActivity::class.java)
            // Cleanup tqrnd handle (continued from button)
            if (handle != 0.toLong()) tQRND.tQrndCloseJ(handle)
            startActivity(tqrndToLanding)
        }
    }
    // Helper method for converting hex string to byte array
    fun String.decodeHex(): ByteArray {
        check(length % 2 == 0) { "Must have an even length" }
        return chunked(2)
            .map { it.toInt(16).toByte() }
            .toByteArray()
    }

    // Helper method for convenient formatting
    fun byteArrayToString(input: ByteArray): String {
        var decode_string: String = ""
        for (b in 0..input.size - 1) {
            decode_string += String.format("%x", input[b])
        }
        return decode_string
    }
}