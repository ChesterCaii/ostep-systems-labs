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
        printf("Child about to run /bin/ls using execl()\n");
        fflush(stdout);

        execl("/bin/ls", "ls", "-l", NULL);

        perror("execl failed");
        exit(1);
    } else {
        wait(NULL);
        printf("Parent: child finished\n");
    }

    return 0;
}