#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int pipefd[2];

    if (pipe(pipefd) < 0) {
        perror("pipe failed");
        exit(1);
    }

    int rc1 = fork();
    if (rc1 < 0) {
        perror("fork failed");
        exit(1);
    }

    if (rc1 == 0) {
        close(pipefd[0]);
        dup2(pipefd[1], STDOUT_FILENO);
        close(pipefd[1]);

        execlp("ls", "ls", NULL);
        perror("execlp ls failed");
        exit(1);
    }

    int rc2 = fork();
    if (rc2 < 0) {
        perror("fork failed");
        exit(1);
    }

    if (rc2 == 0) {
        close(pipefd[1]);
        dup2(pipefd[0], STDIN_FILENO);
        close(pipefd[0]);

        execlp("wc", "wc", "-l", NULL);
        perror("execlp wc failed");
        exit(1);
    }

    close(pipefd[0]);
    close(pipefd[1]);

    waitpid(rc1, NULL, 0);
    waitpid(rc2, NULL, 0);

    return 0;
}