/// @file audio.c
/// @author Alexander Wallace
/// A testing file for using ALSA for capturing audio, and turning inot bytestrings for UDP connections

#include "audio.h"

/*

This example reads from the default PCM device
and writes to standard output for 5 seconds of data.

*/

/* Use the newer ALSA API */
#define ALSA_PCM_NEW_HW_PARAMS_API
#define FRAMES 320
#define BYTES_PER_FRAME 2
#define SAMPLE_RATE     16000
#define CHANNELS        1
#define FRAMES          320
#define BYTES_PER_FRAME 2

void record_audio()
{
    snd_pcm_t *handle;
    int err;

    uint8_t buffer[FRAMES * BYTES_PER_FRAME];

    // Opens default microphone with error handling
    err = snd_pcm_open(
        &handle,
        "default",
        SND_PCM_STREAM_CAPTURE,
        0
    );
    if (err < 0) {
        fprintf(stderr, "Open error: %s\n",
                snd_strerror(err));
        return;
    }

    // Configure the audio stream
    err = snd_pcm_set_params(
        handle,
        SND_PCM_FORMAT_S16_LE,
        SND_PCM_ACCESS_RW_INTERLEAVED,
        CHANNELS,
        SAMPLE_RATE,
        1,
        100000
    );

    if (err < 0) {
        fprintf(stderr, "Setup error: %s\n",
                snd_strerror(err));

        snd_pcm_close(handle);
        return;
    }

    // Continuously capture audio
    while (1) {
        snd_pcm_sframes_t frames_read;

        frames_read = snd_pcm_readi(
            handle,
            buffer,
            FRAMES
        );

        // Handle capture errors
        if (frames_read < 0) {
            err = snd_pcm_recover(
                handle, (int)frames_read, 0
            );

            if (err < 0) {
                fprintf(stderr, "Read error: %s\n",
                        snd_strerror(err));
                break;
            }

            continue;
        }

        size_t bytes_read =
            (size_t)frames_read * BYTES_PER_FRAME;

        // Print the raw audio bytes
        for (size_t i = 0; i < bytes_read; i++) {
            printf("%02X ", (unsigned int)buffer[i]);
        }

        printf("\n");
        fflush(stdout);
    }

    snd_pcm_close(handle);
}