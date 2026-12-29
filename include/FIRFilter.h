#ifndef FIRFILTER_H
#define FIRFILTER_H

#include<complex.h>
#include<stddef.h>

typedef struct FIRFilter {
    int sample_rate;
    int decimation_factor;
    float center_freq;
    int bandwidth;

    int num_taps;
    float *lpf_taps;
    float _Complex nco;
    float _Complex nco_step;
    float _Complex *history;
    int history_index;
    int decimation_count;

    void (*destroy)(struct FIRFilter* self);
} FIRFilter;

FIRFilter* fir_filter_create(int sample_rate, int decimation_factor, float center_freq, int bandwidth);

void set_fir_bandwidth(FIRFilter* self, int bandwidth);
void set_fir_center(FIRFilter* self, float center_freq);
void fir_reset(FIRFilter* self);

//input const because fir filter will not modify input just read and store in ooutput
int fir_process(FIRFilter* fir, const float _Complex *input, float _Complex *output, int n);

#endif