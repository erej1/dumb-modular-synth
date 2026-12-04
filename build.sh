#!/bin/sh
gcc src/main.c src/oscillator.c -lm -l jack -o dumb_modular_synth
