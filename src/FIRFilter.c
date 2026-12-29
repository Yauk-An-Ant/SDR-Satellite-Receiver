#include "FIRFilter.h"
#include "window.h"
#include <stdlib.h>
#include <math.h>
#include <string.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

static void fir_filter_destroy(FIRFilter* self);
void init_lpf_taps(FIRFilter* fir, window_function window);
void update_nco_step(FIRFilter* fir);

void init_lpf_taps(FIRFilter* fir, window_function window) {
    float cutoff = fir->bandwidth / 2.0f / fir->sample_rate;
    if(cutoff > 0.5f)    cutoff = 0.5f; //make sure below nyquist frequency
    int num_taps = fir->num_taps;
    int center_index = (num_taps - 1) / 2;
    int offset = 0;
    float sum = 0;

    float* ideal_taps = (float*)malloc(num_taps * sizeof(float));

    for(int i = 0; i < num_taps; i++) {
        offset = i - center_index;
        if(offset == 0)     ideal_taps[i] = 2 * cutoff;
        else {
            ideal_taps[i] = sinf(2 * M_PI * cutoff * offset) / (M_PI * offset);
        }
        fir->lpf_taps[i] = ideal_taps[i] * window_eval(i, num_taps, window);
        sum += fir->lpf_taps[i];
    }

    if(fabsf(sum) > 1e-12f) {
        for(int i = 0; i < num_taps; i++) {
            fir->lpf_taps[i] /= sum;
        }
    }

    free(ideal_taps);
}

void update_nco_step(FIRFilter* fir) {
    if(!fir || fir->sample_rate <= 0)    return;
    float dtheta = 2.0f * M_PI * fir->center_freq / fir->sample_rate;
    float _Complex step = cosf(dtheta) - sinf(dtheta) * I; 
    fir->nco_step = step;
}

FIRFilter* fir_filter_create(int sample_rate, int decimation_factor, float center_freq, int bandwidth) {
    int valid = (sample_rate > 0) && (decimation_factor > 0) && (bandwidth > 0) && (bandwidth / 2 < sample_rate);
    if(!valid)  return NULL; 
        
    FIRFilter* fir = (FIRFilter*)malloc(sizeof(FIRFilter));
    if(!fir)    return NULL;

    //set values
    fir->destroy = fir_filter_destroy;
    fir->sample_rate = sample_rate;
    fir->decimation_factor = decimation_factor;
    fir->center_freq = center_freq;
    fir->bandwidth = bandwidth;

    //initialize nco phasor to 1 + j0
    fir->nco = 1.0f + 0.0f * I;

    //calculate tap number N = A * sample rate / (transition bandwidth)
    int num_taps = (int)ceilf((window_tap_factor(BLACKMAN_HARRIS) * sample_rate) / (0.25 * bandwidth));
    if(!(num_taps%2))   num_taps++;
    
    fir->num_taps = num_taps;
    fir->lpf_taps = (float*)malloc(fir->num_taps * sizeof(float));
    fir->history = (float _Complex *)malloc(fir->num_taps * sizeof(float _Complex));
    fir->history_index = 0;
    if(!fir->lpf_taps || !fir->history) {
        fir->destroy(fir);
        return NULL;
    }

    memset(fir->history, 0, fir->num_taps * sizeof(float _Complex));
    init_lpf_taps(fir, BLACKMAN_HARRIS);
    update_nco_step(fir);

    return fir;
}

void fir_filter_destroy(FIRFilter* self) {
    if(!self) return;
    free(self->lpf_taps);
    free(self->history);
    free(self);
}

void set_fir_bandwidth(FIRFilter* self, int bandwidth) {
    if(!self || bandwidth <= 0 || (bandwidth / 2) <= self->sample_rate) return;
    self->bandwidth = bandwidth;
}

void set_fir_center(FIRFilter* self, float center_freq) {
    if(!self) return;
    self->center_freq = center_freq;
}

void fir_reset(FIRFilter* self) {
    if(!self) return;

    //reset history, nco, decimation count
    memset(self->history, 0, sizeof(float _Complex) * self->num_taps);
    self->nco = 1.0f + 0.0f * I;
    self->decimation_count = 0;
}

int fir_process(FIRFilter* fir, const float _Complex *input, float _Complex *output, int n) {
    if(!fir || !input || !output || fir->num_taps <= 0 || fir->decimation_factor <= 0 || n <= 0)    return 0;

    int samples_processed = 0;
    for(int k = 0; k < n; k++) {
        //update nco with nco_step (theta += dtheta)
        fir->nco *= fir->nco_step;

        //renorm nco every 1000 samples
        if(k % 1000 == 0) {
            float mag = cabsf(fir->nco);
            if(mag > 0)
                fir->nco /= mag;
        }

        //mix to baseband
        float _Complex sample = input[k] * fir->nco;
        fir->history[fir->history_index] = sample;
        
        //index increments
        int newest = fir->history_index;
        fir->history_index = (fir->history_index + 1) % fir->num_taps;
        fir->decimation_count++;

        
        if(fir->decimation_count == fir->decimation_factor) {
            //discrete conv
            float _Complex conv = 0.0f + 0.0f * I;
            for(int i = 0; i < fir->num_taps; i++) {
                conv += fir->lpf_taps[i] * fir->history[(newest + fir->num_taps - i) % fir->num_taps];
            }

            output[samples_processed] = conv;
            samples_processed++;
            fir->decimation_count = 0;
        }
    }

    return samples_processed;
}

