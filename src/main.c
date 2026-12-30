#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>
#include "BinaryFileSource.h"
#include "FIRFilter.h"
#include "test.h"

#define CHUNK_SIZE 1024

//test for milestone 1
int file_test();
//test for milestone 2
int fir_test();
static float avg_magnitude(const float _Complex *buf, int start_idx, int end_idx);

int main() {
    return fir_test();
}

int file_test() {
    ISource* isource = (ISource*)binary_file_source_create("../data/test_recording.bin");
    if(!isource) {
        printf("Failed to open file source\n");
        return 1;
    }
 
    float _Complex buffer[CHUNK_SIZE];
    size_t total_samples_read = 0;
    size_t chunks_processed = 0;
    size_t samples_read = 0;

    while((samples_read = isource->read(isource, buffer, CHUNK_SIZE)) > 0) {
        chunks_processed++;
        total_samples_read += samples_read;

        printf("Chunk %zu: Read %zu samples, Total samples: %zu\n", chunks_processed, samples_read, total_samples_read);
    }

    printf("Successfully read %zu samples from %zu chunks in file.\n", total_samples_read, chunks_processed);
    isource->destroy(isource);
    return 0;
}

// Milestone 2 Tests (FIR Filter/Channelization)
int fir_test() {
    //test on 200 Hz sinusoid
    int decimation_factor = 4;
    int n = 1000;
    int out_n = 0;
    float _Complex *output = (float _Complex*)malloc(sizeof(float _Complex) * n);
    if(!output)     return 1;
    FIRFilter* fir = fir_filter_create(1000, decimation_factor, 75.0f, 50);
    out_n = fir_process(fir, sine_200hz_1000, output, n);
    float mag_200 = avg_magnitude(output, 0, out_n);

    out_n = fir_process(fir, sine_75hz_1000, output, n);    
    float mag_75 = avg_magnitude(output, 0, out_n);

    printf("200 Hz avg mag: %.4f  75 Hz avg mag: %.4f\n", mag_200, mag_75);
    if (mag_75 <= mag_200) {
        printf("FAIL\n");
    }

    //mutli frequency test
    float _Complex *multi_freq = (float _Complex*) malloc(sizeof(float _Complex) * n);
    for(int i = 0; i < n; i++) {
        multi_freq[i] = sine_200hz_1000[i] + sine_75hz_1000[i];
    }
    out_n = fir_process(fir, multi_freq, output, n);
    printf("200Hz+75Hz avg mag: %.4f\n", avg_magnitude(output, 0, out_n)); //should be around 0.5

    fir->destroy(fir);
    free(output);
    return 0;
}

static float avg_magnitude(const float _Complex *buf, int start_idx, int end_idx) {
    if (buf == NULL || start_idx < 0 || end_idx <= start_idx) {
        return 0.0f;
    }
    float sum = 0.0f;
    for (int i = start_idx; i < end_idx; i++) {
        sum += cabsf(buf[i]);
    }
    return sum / (float)(end_idx - start_idx);
}