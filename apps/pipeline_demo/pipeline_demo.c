// SPDX-License-Identifier: MIT
/*
 * Multi-thread pipeline skeleton:
 * Capture -> Preprocess -> Inference -> Output
 */

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define QUEUE_SIZE 8
#define FRAME_COUNT 100

typedef struct {
    int id;
    struct timespec ts_capture;
} frame_t;

typedef struct {
    frame_t buf[QUEUE_SIZE];
    int head, tail, count;
    pthread_mutex_t mutex;
    pthread_cond_t not_empty;
    pthread_cond_t not_full;
} queue_t;

static queue_t q1, q2, q3;
static volatile int done_capture = 0;

static void queue_init(queue_t *q)
{
    q->head = q->tail = q->count = 0;
    pthread_mutex_init(&q->mutex, NULL);
    pthread_cond_init(&q->not_empty, NULL);
    pthread_cond_init(&q->not_full, NULL);
}

static void queue_push(queue_t *q, frame_t f)
{
    pthread_mutex_lock(&q->mutex);
    while (q->count == QUEUE_SIZE)
        pthread_cond_wait(&q->not_full, &q->mutex);
    q->buf[q->tail] = f;
    q->tail = (q->tail + 1) % QUEUE_SIZE;
    q->count++;
    pthread_cond_signal(&q->not_empty);
    pthread_mutex_unlock(&q->mutex);
}

static int queue_pop(queue_t *q, frame_t *f)
{
    pthread_mutex_lock(&q->mutex);
    while (q->count == 0) {
        if (done_capture) {
            pthread_mutex_unlock(&q->mutex);
            return 0;
        }
        pthread_cond_wait(&q->not_empty, &q->mutex);
    }
    *f = q->buf[q->head];
    q->head = (q->head + 1) % QUEUE_SIZE;
    q->count--;
    pthread_cond_signal(&q->not_full);
    pthread_mutex_unlock(&q->mutex);
    return 1;
}

static long diff_us(struct timespec a, struct timespec b)
{
    return (b.tv_sec - a.tv_sec) * 1000000L + (b.tv_nsec - a.tv_nsec) / 1000L;
}

static void *capture_thread(void *arg)
{
    (void)arg;
    for (int i = 0; i < FRAME_COUNT; ++i) {
        frame_t f = {.id = i};
        clock_gettime(CLOCK_MONOTONIC, &f.ts_capture);
        usleep(10000);  // simulate 100 FPS camera input
        queue_push(&q1, f);
    }
    done_capture = 1;
    pthread_cond_broadcast(&q1.not_empty);
    return NULL;
}

static void *preprocess_thread(void *arg)
{
    (void)arg;
    frame_t f;
    while (queue_pop(&q1, &f)) {
        usleep(5000);  // simulate preprocess
        queue_push(&q2, f);
    }
    pthread_cond_broadcast(&q2.not_empty);
    return NULL;
}

static void *infer_thread(void *arg)
{
    (void)arg;
    frame_t f;
    while (queue_pop(&q2, &f)) {
        usleep(20000); // simulate inference
        queue_push(&q3, f);
    }
    pthread_cond_broadcast(&q3.not_empty);
    return NULL;
}

static void *output_thread(void *arg)
{
    (void)arg;
    int count = 0;
    long total_us = 0;
    frame_t f;
    while (queue_pop(&q3, &f)) {
        struct timespec now;
        clock_gettime(CLOCK_MONOTONIC, &now);
        long latency = diff_us(f.ts_capture, now);
        total_us += latency;
        count++;
        printf("frame=%d e2e_latency=%.2f ms\n", f.id, latency / 1000.0);
    }
    if (count > 0)
        printf("processed=%d avg_e2e_latency=%.2f ms\n", count, total_us / 1000.0 / count);
    return NULL;
}

int main(void)
{
    queue_init(&q1);
    queue_init(&q2);
    queue_init(&q3);

    pthread_t t1, t2, t3, t4;
    pthread_create(&t1, NULL, capture_thread, NULL);
    pthread_create(&t2, NULL, preprocess_thread, NULL);
    pthread_create(&t3, NULL, infer_thread, NULL);
    pthread_create(&t4, NULL, output_thread, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);
    pthread_join(t4, NULL);
    return 0;
}
