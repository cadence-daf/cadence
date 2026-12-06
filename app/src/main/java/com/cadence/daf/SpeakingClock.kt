package com.cadence.daf

private const val HANGOVER_MS = 1_000L

/**
 * Counts speaking time from the voice detector flag, sampled about every 50 ms.
 * Time counts while speech was detected within the last 1000 ms, so short gaps between words keep counting.
 * Each interval counts when the clock was speaking at its start.
 */
class SpeakingClock {
    var speakingMs: Long = 0L
        private set
    var isSpeaking: Boolean = false
        private set

    private var lastMs: Long? = null
    private var lastSpeechMs: Long? = null

    fun update(nowMs: Long, speechNow: Boolean) {
        lastMs?.let { if (isSpeaking) speakingMs += nowMs - it }
        lastMs = nowMs
        if (speechNow) lastSpeechMs = nowMs
        val lastSpeech = lastSpeechMs
        isSpeaking = lastSpeech != null && nowMs - lastSpeech < HANGOVER_MS
    }

    fun reset() {
        speakingMs = 0L
        isSpeaking = false
        lastMs = null
        lastSpeechMs = null
    }
}
