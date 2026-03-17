#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int rc = fork();

    if (rc < 0) {
        perror("fork failed");
        exit(1);
    } else if (rc == 0) {
        close(STDOUT_FILENO);

        printf("This printf goes to closed stdout\n");
        fflush(stdout);

        fprintf(stderr, "Child: stderr still works\n");
        exit(0);
    } else {
        wait(NULL);
        printf("Parent: child finished\n");
    }

    return 0;
}