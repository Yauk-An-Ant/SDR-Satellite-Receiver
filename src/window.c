#include "window.h"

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