#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <sys/wait.h>

int main() {
    int fd = open("q2_output.txt", O_CREAT | O_WRONLY | O_TRUNC, 0644);
    if (fd < 0) {
        perror("open failed");
        exit(1);
    }

    int rc = fork();

    if (rc < 0) {
        perror("fork failed");
        close(fd);
        exit(1);
    } else if (rc == 0) {
        for (int i = 0; i < 5; i++) {
            char buf[100];
            int len = snprintf(buf, sizeof(buf), "Child PID %d writing line %d\n", getpid(), i);
            write(fd, buf, len);
            usleep(10000);
        }
        close(fd);
    } else {
        for (int i = 0; i < 5; i++) {
            char buf[100];
            int len = snprintf(buf, sizeof(buf), "Parent PID %d writing line %d\n", getpid(), i);
            write(fd, buf, len);
            usleep(10000);
        }
        wait(NULL);
        close(fd);
    }

    return 0;
}