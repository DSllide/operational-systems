#include <pthread.h>
#include <stdio.h>
#include <string.h>

#define THREADS 4
#define ITERATIONS 1000000

static int counter;
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

static void *increment(void *argument)
{
    (void)argument;
    for (int i = 0; i < ITERATIONS; ++i) {
        pthread_mutex_lock(&lock);
        ++counter;
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

int main(void)
{
    pthread_t threads[THREADS];
    int started = 0;
    int result = 0;

    for (int i = 0; i < THREADS; ++i) {
        int error = pthread_create(&threads[i], NULL, increment, NULL);
        if (error != 0) {
            fprintf(stderr, "pthread_create: %s\n", strerror(error));
            result = 1;
            break;
        }
        ++started;
    }
    for (int i = 0; i < started; ++i) {
        int error = pthread_join(threads[i], NULL);
        if (error != 0) {
            fprintf(stderr, "pthread_join: %s\n", strerror(error));
            result = 1;
        }
    }

    if (result == 0) {
        printf("Очікувано: %d\nОтримано:  %d\n", THREADS * ITERATIONS, counter);
    }
    return result;
}
