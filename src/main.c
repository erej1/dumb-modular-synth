#include <stdio.h>
#include <unistd.h>
#include <jack/jack.h>

#include "../headers/oscillator.h"

jack_port_t *out_left;
jack_port_t *out_right;
float sample_rate;
float sample_number = 0;
float sine_frequency = 440;

int process_stereo(jack_nframes_t nframes, void *arg) {

    float *out_left_buffer = (float*) jack_port_get_buffer(out_left, nframes);
    float *out_right_buffer = (float*) jack_port_get_buffer(out_right, nframes);

    for (int i=0; i < nframes; ++i) {
        float time = sample_number / sample_rate;

        out_left_buffer[i] = 0.5 * generate_sine(sine_frequency, 0, 1, time);
        out_right_buffer[i] = 0.5 * generate_sine(sine_frequency, 0, 1, time);

        ++sample_number;
    }

    if (sample_number > sample_rate) {
        sample_number -= sample_rate;
    }

    return 0;
}

int main() {
    printf("Starting program!\n");

    jack_client_t *client = jack_client_open("dumb-modular-synth" , JackNoStartServer, NULL);

    if (client == NULL) {
        fprintf(stderr, "Connection to jack failed.\n");
        return 1;
    }

    sample_rate = (float) jack_get_sample_rate(client);
    printf("Sample rate: %f\n", sample_rate);

    out_left = jack_port_register(client, "out_left", JACK_DEFAULT_AUDIO_TYPE, JackPortIsOutput, 0);
    out_right = jack_port_register(client, "out_right", JACK_DEFAULT_AUDIO_TYPE, JackPortIsOutput, 0);

    if (out_left == NULL) {
        printf("Registering output port failed.\n");
        jack_client_close(client);
        return 1;
    }

    jack_set_process_callback(client, process_stereo, NULL);
    jack_activate(client);

    sleep(120);
    jack_client_close(client);
    return 0;
}