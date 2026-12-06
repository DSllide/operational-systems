#include <pthread.h>
#include <stdio.h>
#include <string.h>

#define ARRAY_SIZE 100
#define NUM_THREADS 4

typedef struct {
    const int *data;
    int start;
    int end;
    long sum;
} Slice;

static void *sum_slice(void *argument)
{
    Slice *slice = argument;
    for (int i = slice->start; i < slice->end; ++i) {
        slice->sum += slice->data[i];
    }
    return NULL;
}

int main(void)
{
    static int data[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; ++i) {
        data[i] = i + 1;
    }

    pthread_t threads[NUM_THREADS];
    Slice slices[NUM_THREADS];
    int started = 0;
    int result = 0;
    for (int i = 0; i < NUM_THREADS; ++i) {
        slices[i] = (Slice){data, i * ARRAY_SIZE / NUM_THREADS,
                            (i + 1) * ARRAY_SIZE / NUM_THREADS, 0};
        int error = pthread_create(&threads[i], NULL, sum_slice, &slices[i]);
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
            total += slices[i].sum;
        }
    }
    if (result == 0) {
        printf("Сума 1..%d = %ld\n", ARRAY_SIZE, total);
    }
    return result;
}
