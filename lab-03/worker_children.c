#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

#define CHILDREN 3

int main(void)
{
    pid_t children[CHILDREN];
    int started = 0;
    int result = 0;

    for (int i = 0; i < CHILDREN; ++i) {
        pid_t child = fork();
        if (child == -1) {
            perror("fork");
            result = 1;
            break;
        }
        if (child == 0) {
            sleep(1);
            if (i == 1) {
                abort();
            }
            _exit(10 + i);
        }
        children[started++] = child;
    }

    for (int i = 0; i < started; ++i) {
        int status;
        pid_t waited;
        do {
            waited = waitpid(children[i], &status, 0);
        } while (waited == -1 && errno == EINTR);
        if (waited == -1) {
            perror("waitpid");
            result = 1;
        } else if (WIFEXITED(status)) {
            printf("Нащадок %d: код завершення %d\n", i, WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)) {
            printf("Нащадок %d: сигнал %d\n", i, WTERMSIG(status));
        }
    }
    return result;
}
