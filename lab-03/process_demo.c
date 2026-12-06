#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
    if (argc > 2) {
        fprintf(stderr, "Використання: %s [echo|ls|ім'я_програми]\n", argv[0]);
        return 1;
    }
    const char *program = argc == 2 ? argv[1] : "echo";
    printf("Батько: pid=%ld, ppid=%ld\n", (long)getpid(), (long)getppid());
    fflush(NULL);

    pid_t child = fork();
    if (child == -1) {
        perror("fork");
        return 1;
    }
    if (child == 0) {
        printf("Нащадок: pid=%ld, ppid=%ld\n", (long)getpid(), (long)getppid());
        fflush(NULL);
        if (strcmp(program, "ls") == 0) {
            execlp(program, program, "-l", (char *)NULL);
        } else if (strcmp(program, "echo") == 0) {
            execlp(program, program, "Нащадок запустив команду echo", (char *)NULL);
        } else {
            execlp(program, program, (char *)NULL);
        }
        perror("execlp");
        _exit(127);
    }

    int status;
    pid_t waited;
    do {
        waited = waitpid(child, &status, 0);
    } while (waited == -1 && errno == EINTR);
    if (waited == -1) {
        perror("waitpid");
        return 1;
    }
    if (WIFEXITED(status)) {
        printf("Батько: нащадок завершився з кодом %d\n", WEXITSTATUS(status));
    } else if (WIFSIGNALED(status)) {
        printf("Батько: нащадок завершився від сигналу %d\n", WTERMSIG(status));
    }
    return 0;
}
