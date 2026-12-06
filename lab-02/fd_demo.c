#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>

#ifndef OFFSET
#define OFFSET 11
#endif

#ifndef SLICE_SIZE
#define SLICE_SIZE 6
#endif

int main(void)
{
    const char path[] = "notes.txt";
    const char line[] = "Hello from lab-02\n";
    char buffer[64];

    int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        perror("open (write)");
        return 1;
    }
    if (write(fd, line, sizeof(line) - 1) != (ssize_t)(sizeof(line) - 1)) {
        fputs("Не вдалося записати весь рядок\n", stderr);
        close(fd);
        return 1;
    }
    if (close(fd) == -1) {
        perror("close (write)");
        return 1;
    }

    fd = open(path, O_RDONLY);
    if (fd == -1) {
        perror("open (read)");
        return 1;
    }
    ssize_t count = read(fd, buffer, sizeof(buffer) - 1);
    if (count == -1) {
        perror("read");
        close(fd);
        return 1;
    }
    buffer[count] = '\0';
    printf("Прочитано %zd байтів: %s", count, buffer);

    if (lseek(fd, OFFSET, SEEK_SET) == -1) {
        perror("lseek");
        close(fd);
        return 1;
    }
    count = read(fd, buffer, SLICE_SIZE);
    if (count == -1) {
        perror("read");
        close(fd);
        return 1;
    }
    buffer[count] = '\0';
    printf("Зі зміщення %d прочитано %zd байтів: %s\n", OFFSET, count, buffer);

    if (close(fd) == -1) {
        perror("close (read)");
        return 1;
    }
    return 0;
}
