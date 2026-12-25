#include "window.h"
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif


float window_tap_factor(window_function fn) {
    switch(fn) {
        case(HANN): return 3.1f;
        case(HAMMING): return 3.3f;
        case(BLACKMAN): return 4.0f;
        case(BLACKMAN_HARRIS): return 5.0f;
        default: return 5.0f;
    }
}

float window_eval(int i, int n, window_function window) {
    switch(window) {
        case(HANN): return hann_eval(i, n);
        case(HAMMING): return hamming_eval(i, n);
        case(BLACKMAN): return blackman_eval(i, n);
        case(BLACKMAN_HARRIS): return blackman_harris_eval(i, n);
        default: return blackman_harris_eval(i, n);
    }
}

float hann_eval(int i, int n) {
    if(n <= 1)      return 1.0f;
    float hann = 0.5f - 0.5f * cosf((2 * M_PI * i) / (n - 1.0));
    return hann;
}

float hamming_eval(int i, int n) {
    if(n <= 1)      return 1.0f;
    float hamming = 0.54f - 0.46f * cosf((2.0f * M_PI * i) / (n - 1.0f)); 
    return hamming;
}

float blackman_eval(int i, int n) {
    if(n <= 1)      return 1.0f;
    float blackman = 0.42f - 0.5f * cosf((2.0f * M_PI * i) / (n - 1.0f)) + 0.08 * cosf((4.0f * M_PI * i) / (n - 1.0f));
    return blackman;
}

float blackman_harris_eval(int i, int n) {
    if(n <= 1)      return 1.0f;
    float blackman_harris = 0.35875f - 	0.48829f * cosf((2.0f * M_PI * i) / (n - 1.0f)) + 0.14128f * cosf((4.0f * M_PI * i) / (n - 1.0f)) - 	0.01168f * cosf((6.0f * M_PI * i) / (n - 1.0f));
    return blackman_harris;
}