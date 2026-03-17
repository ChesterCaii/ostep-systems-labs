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
        printf("Child: PID %d running\n", getpid());
        sleep(1);
        printf("Child: exiting\n");
        exit(42);
    } else {
        int status;
        pid_t result = waitpid(rc, &status, 0);

        printf("Parent: waitpid() returned %d\n", result);

        if (WIFEXITED(status)) {
            printf("Parent: child exit status = %d\n", WEXITSTATUS(status));
        }
    }

    return 0;
}