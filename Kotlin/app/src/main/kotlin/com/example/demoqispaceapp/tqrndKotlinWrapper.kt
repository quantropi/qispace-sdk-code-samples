package com.example.demoqispaceapp

class tqrndKotlinWrapper {

    // Load the TQRND SDK APIs from the native library
    external fun tQrndInitJ(handle: Long): Long
    external fun tQrndReadJ(handle: Long, rand: ByteArray, rand_len: Int): Int
    external fun tQrndCloseJ(handle: Long): Int

    companion object {
        init {
            System.loadLibrary("native-lib")
        }
    }
}