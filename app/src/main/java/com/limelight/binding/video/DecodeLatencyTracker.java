package com.limelight.binding.video;

/**
 * Allocation-free correlation of MediaCodec input and output timestamps.
 */
final class DecodeLatencyTracker {
    private static final int CAPACITY = 256;

    private final long[] presentationTimesUs = new long[CAPACITY];
    private final long[] enqueueTimesNs = new long[CAPACITY];
    private int nextIndex;

    synchronized void onEnqueue(long presentationTimeUs, long enqueueTimeNs) {
        presentationTimesUs[nextIndex] = presentationTimeUs;
        enqueueTimesNs[nextIndex] = enqueueTimeNs;
        nextIndex = (nextIndex + 1) % CAPACITY;
    }

    synchronized void onQueueFailed(long presentationTimeUs) {
        clearEntry(presentationTimeUs);
    }

    synchronized void onDequeue(VideoStats stats, long presentationTimeUs, long dequeueTimeNs) {
        for (int offset = 1; offset <= CAPACITY; offset++) {
            int index = (nextIndex - offset + CAPACITY) % CAPACITY;
            if (presentationTimesUs[index] != presentationTimeUs) {
                continue;
            }

            long enqueueTimeNs = enqueueTimesNs[index];
            presentationTimesUs[index] = 0;
            enqueueTimesNs[index] = 0;
            long latencyUs = (dequeueTimeNs - enqueueTimeNs) / 1000L;
            if (enqueueTimeNs != 0 && latencyUs >= 0 && latencyUs < 1_000_000L) {
                stats.decoderTimeUs += latencyUs;
                stats.decoderSamples++;
                return;
            }
            break;
        }
        stats.decoderMisses++;
    }

    synchronized void clear() {
        for (int i = 0; i < CAPACITY; i++) {
            presentationTimesUs[i] = 0;
            enqueueTimesNs[i] = 0;
        }
        nextIndex = 0;
    }

    private void clearEntry(long presentationTimeUs) {
        for (int offset = 1; offset <= CAPACITY; offset++) {
            int index = (nextIndex - offset + CAPACITY) % CAPACITY;
            if (presentationTimesUs[index] == presentationTimeUs) {
                presentationTimesUs[index] = 0;
                enqueueTimesNs[index] = 0;
                return;
            }
        }
    }
}
