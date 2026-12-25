#ifndef WINDOW_H
#define WINDOW_H

#include<complex.h>
#include<stddef.h>

typedef enum {
    HANN,
    HAMMING,
    BLACKMAN,
    BLACKMAN_HARRIS
} window_function;

static float window_eval(int i, int n, window_function window);
static float window_tap_factor(window_function fn);

float hann_eval(int i, int n);
float hamming_eval(int i, int n);
float blackman_eval(int i, int n);
float blackman_harris_eval(int i, int n);

#endif