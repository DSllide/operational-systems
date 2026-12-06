#define _POSIX_C_SOURCE 200809L

#include <errno.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#define THREADS 4

#ifndef MAX_ACTIVE
#define MAX_ACTIVE 2
#endif

static sem_t permits;
static pthread_mutex_t stats_lock = PTHREAD_MUTEX_INITIALIZER;
static int active;
static int peak;

typedef struct {
    int id;
    int failed;
} Job;

static void *worker(void *argument)
{
    Job *job = argument;
    while (sem_wait(&permits) == -1) {
        if (errno != EINTR) {
            perror("sem_wait");
            job->failed = 1;
            return NULL;
        }
    }

    pthread_mutex_lock(&stats_lock);
    ++active;
    if (active > peak) {
        peak = active;
    }
    printf("Потік %d увійшов, активних: %d\n", job->id, active);
    pthread_mutex_unlock(&stats_lock);

    struct timespec pause = {.tv_nsec = 50000000};
    while (nanosleep(&pause, &pause) == -1 && errno == EINTR) {
    }

    pthread_mutex_lock(&stats_lock);
    --active;
    pthread_mutex_unlock(&stats_lock);
    if (sem_post(&permits) == -1) {
        perror("sem_post");
        job->failed = 1;
    }
    return NULL;
}

int main(void)
{
    if (sem_init(&permits, 0, MAX_ACTIVE) == -1) {
        perror("sem_init");
        return 1;
    }

    pthread_t threads[THREADS];
    Job jobs[THREADS];
    int started = 0;
    int result = 0;
    for (int i = 0; i < THREADS; ++i) {
        jobs[i] = (Job){.id = i};
        int error = pthread_create(&threads[i], NULL, worker, &jobs[i]);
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
        } else if (jobs[i].failed) {
            result = 1;
        }
    }

    if (result == 0) {
        printf("Максимальна кількість одночасних активних: %d (межа %d)\n",
               peak, MAX_ACTIVE);
        sem_destroy(&permits);
    }
    return result;
}
