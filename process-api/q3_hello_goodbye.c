#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    int rc = fork();

    if (rc < 0) {
        perror("fork failed");
        exit(1);
    } else if (rc == 0) {
        printf("hello\n");
        fflush(stdout);
    } else {
        usleep(50000);
        printf("goodbye\n");
        fflush(stdout);
    }

    return 0;
}