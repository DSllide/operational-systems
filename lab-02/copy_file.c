#define _POSIX_C_SOURCE 200809L

#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>

static int copy_contents(int source, int target)
{
    char buffer[4096];
    for (;;) {
        ssize_t count = read(source, buffer, sizeof(buffer));
        if (count == 0) {
            return 0;
        }
        if (count < 0) {
            if (errno == EINTR) {
                continue;
            }
            perror("read");
            return 1;
        }
        for (ssize_t offset = 0; offset < count;) {
            ssize_t written = write(target, buffer + offset, (size_t)(count - offset));
            if (written < 0 && errno == EINTR) {
                continue;
            }
            if (written <= 0) {
                if (written == 0) {
                    errno = EIO;
                }
                perror("write");
                return 1;
            }
            offset += written;
        }
    }
}

int main(int argc, char *argv[])
{
    if (argc != 3) {
        fprintf(stderr, "Використання: %s <джерело> <призначення>\n", argv[0]);
        return 1;
    }
    int source = open(argv[1], O_RDONLY);
    if (source == -1) {
        perror(argv[1]);
        return 1;
    }
    int target = open(argv[2], O_WRONLY | O_CREAT, 0644);
    if (target == -1) {
        perror(argv[2]);
        close(source);
        return 1;
    }

    struct stat source_info;
    struct stat target_info;
    int result = 1;

    if (fstat(source, &source_info) == -1 || fstat(target, &target_info) == -1) {
        perror("fstat");
    } else if (source_info.st_dev == target_info.st_dev &&
               source_info.st_ino == target_info.st_ino) {
        fputs("Джерело і призначення вказують на один файл\n", stderr);
    } else if (ftruncate(target, 0) == -1) {
        perror("ftruncate");
    } else {
        result = copy_contents(source, target);
    }
    if (close(target) == -1) {
        perror("close");
        result = 1;
    }
    close(source);
    return result;
}
