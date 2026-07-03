// SPDX-License-Identifier: MIT
/*
 * NEON preprocess benchmark skeleton.
 * On x86 it falls back to scalar C. On ARM, add NEON intrinsics in neon_normalize_u8().
 */

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static long diff_us(struct timespec a, struct timespec b)
{
    return (b.tv_sec - a.tv_sec) * 1000000L + (b.tv_nsec - a.tv_nsec) / 1000L;
}

static void scalar_normalize_u8(const uint8_t *src, float *dst, size_t n, float mean, float scale)
{
    for (size_t i = 0; i < n; ++i)
        dst[i] = ((float)src[i] - mean) * scale;
}

static void neon_normalize_u8(const uint8_t *src, float *dst, size_t n, float mean, float scale)
{
#if defined(__ARM_NEON) || defined(__ARM_NEON__)
    /* TODO: implement with NEON intrinsics, e.g. vld1_u8 / vmovl_u8 / vcvtq_f32_u32 */
    scalar_normalize_u8(src, dst, n, mean, scale);
#else
    scalar_normalize_u8(src, dst, n, mean, scale);
#endif
}

int main(int argc, char **argv)
{
    size_t n = 640 * 480 * 3;
    int loops = 100;
    if (argc >= 2) n = (size_t)atoll(argv[1]);
    if (argc >= 3) loops = atoi(argv[2]);

    uint8_t *src = malloc(n);
    float *dst = malloc(n * sizeof(float));
    if (!src || !dst) {
        fprintf(stderr, "allocation failed\n");
        return 1;
    }

    for (size_t i = 0; i < n; ++i)
        src[i] = (uint8_t)(i % 255);

    struct timespec t1, t2;
    clock_gettime(CLOCK_MONOTONIC, &t1);
    for (int i = 0; i < loops; ++i)
        neon_normalize_u8(src, dst, n, 127.5f, 1.0f / 127.5f);
    clock_gettime(CLOCK_MONOTONIC, &t2);

    printf("normalize bytes=%zu loops=%d avg=%.3f ms\n", n, loops, diff_us(t1, t2) / 1000.0 / loops);
    printf("sample=%f\n", dst[n / 2]);

    free(src);
    free(dst);
    return 0;
}
