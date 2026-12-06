#include <pthread.h>
#include <stdio.h>
#include <string.h>

#ifndef NUM_THREADS
#define NUM_THREADS 4
#endif

#ifndef TERMS
#define TERMS 10
#endif

typedef struct {
    long index;
    long result;
} Job;

static void *worker(void *argument)
{
    Job *job = argument;
    for (long value = 1; value <= TERMS; ++value) {
        job->result += value + job->index * 1000;
    }
    printf("Потік %ld: часткова сума = %ld\n", job->index, job->result);
    return NULL;
}

int main(void)
{
    pthread_t threads[NUM_THREADS];
    Job jobs[NUM_THREADS];
    int started = 0;
    int result = 0;

    for (int i = 0; i < NUM_THREADS; ++i) {
        jobs[i] = (Job){.index = i};
        int error = pthread_create(&threads[i], NULL, worker, &jobs[i]);
        if (error != 0) {
            fprintf(stderr, "pthread_create: %s\n", strerror(error));
            result = 1;
            break;
        }
        ++started;
    }

    long total = 0;
    for (int i = 0; i < started; ++i) {
        int error = pthread_join(threads[i], NULL);
        if (error != 0) {
            fprintf(stderr, "pthread_join: %s\n", strerror(error));
            result = 1;
        } else {
            total += jobs[i].result;
        }
    }
    if (result == 0) {
        printf("Загальна сума: %ld\n", total);
    }
    return result;
}
