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
        printf("Child: calling wait()\n");
        int status;
        pid_t result = wait(&status);
        printf("Child: wait() returned %d\n", result);
        perror("Child wait");
    } else {
        int status;
        pid_t finished = wait(&status);

        printf("Parent: wait() returned child PID %d\n", finished);

        if (WIFEXITED(status)) {
            printf("Parent: child exited with status %d\n", WEXITSTATUS(status));
        }
    }

    return 0;
}