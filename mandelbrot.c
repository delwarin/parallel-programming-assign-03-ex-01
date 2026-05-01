#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <omp.h>

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#define X        1280
#define Y        720
#define MAX_ITER 10000

void calc_mandelbrot(uint8_t image[Y][X], int threads, omp_sched_t sched, int chunk) {
    omp_set_schedule(sched, chunk);

    #pragma omp parallel for num_threads(threads) schedule(runtime) collapse(1)
    for (int py = 0; py < Y; py++) {
        for (int px = 0; px < X; px++) {
            double cx = -2.5 + (double)px / X * 3.5;
            double cy = -1.0 + (double)py / Y * 2.0;

            double x = 0.0, y = 0.0;
            int iteration = 0;

            while (x*x + y*y <= 4.0 && iteration < MAX_ITER) {
                double x_tmp = x*x - y*y + cx;
                y = 2.0*x*y + cy;
                x = x_tmp;
                iteration++;
            }

            image[py][px] = (uint8_t)((iteration * 255) / MAX_ITER);
        }
    }
}

int main(int argc, char *argv[]) {
    int threads = 12;
    int chunk   = 1;
    // schedule: 0=static 1=dynamic 2=guided 3=auto
    int sched_id = 0;

    if (argc > 1) threads  = atoi(argv[1]);
    if (argc > 2) sched_id = atoi(argv[2]);
    if (argc > 3) chunk    = atoi(argv[3]);

    omp_sched_t sched;
    const char *sched_name;
    switch (sched_id) {
        case 1:  sched = omp_sched_dynamic; sched_name = "dynamic"; break;
        case 2:  sched = omp_sched_guided;  sched_name = "guided";  break;
        case 3:  sched = omp_sched_auto;    sched_name = "auto";    break;
        default: sched = omp_sched_static;  sched_name = "static";  break;
    }

    uint8_t image[Y][X];

    double start = omp_get_wtime();
    calc_mandelbrot(image, threads, sched, chunk);
    double elapsed = omp_get_wtime() - start;

    printf("schedule=%-8s  threads=%2d  chunk=%d  time=%.4f s\n",
           sched_name, threads, chunk, elapsed);

    const int channel_nr = 1, stride_bytes = 0;
    stbi_write_png("mandelbrot.png", X, Y, channel_nr, image, stride_bytes);

    return EXIT_SUCCESS;
}