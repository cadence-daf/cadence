package com.cadence.daf

import org.junit.Assert.assertEquals
import org.junit.Assert.assertFalse
import org.junit.Assert.assertTrue
import org.junit.Test

class SpeakingClockTest {
    private fun SpeakingClock.feed(fromMs: Long, toMs: Long, speech: Boolean) {
        for (t in fromMs..toMs step 50L) update(t, speech)
    }

    @Test
    fun countsWhileSpeechIsTrue() {
        val clock = SpeakingClock()
        clock.feed(0L, 500L, speech = true)
        assertEquals(500L, clock.speakingMs)
        assertTrue(clock.isSpeaking)
    }

    @Test
    fun countsThroughAHalfSecondGap() {
        val clock = SpeakingClock()
        clock.feed(0L, 1000L, speech = true)
        clock.feed(1050L, 1500L, speech = false)
        assertEquals(1500L, clock.speakingMs)
        assertTrue(clock.isSpeaking)
        clock.update(1550L, speechNow = true)
        assertEquals(1550L, clock.speakingMs)
    }

    @Test
    fun stopsCountingAfterOneSecondOfSilence() {
        val clock = SpeakingClock()
        clock.feed(0L, 1000L, speech = true)
        clock.feed(1050L, 2500L, speech = false)
        assertEquals(2000L, clock.speakingMs)
        assertFalse(clock.isSpeaking)
    }

    @Test
    fun resumesOnTheNextSpeech() {
        val clock = SpeakingClock()
        clock.feed(0L, 1000L, speech = true)
        clock.feed(1050L, 2500L, speech = false)
        clock.update(2550L, speechNow = true)
        assertEquals(2000L, clock.speakingMs)
        clock.update(2600L, speechNow = true)
        assertEquals(2050L, clock.speakingMs)
        assertTrue(clock.isSpeaking)
    }

    @Test
    fun resetReturnsZero() {
        val clock = SpeakingClock()
        clock.feed(0L, 1000L, speech = true)
        clock.reset()
        assertEquals(0L, clock.speakingMs)
        assertFalse(clock.isSpeaking)
        clock.update(10_000L, speechNow = true)
        assertEquals(0L, clock.speakingMs)
    }
}
