#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    int x = 100;

    printf("Before fork: PID %d, x = %d\n", getpid(), x);

    int rc = fork();

    if (rc < 0) {
        perror("fork failed");
        exit(1);
    } 
    else if (rc == 0) {
        // Child process
        printf("Child BEFORE change: PID %d, x = %d\n", getpid(), x);
        
        x = 200;
        
        printf("Child AFTER change: PID %d, x = %d\n", getpid(), x);
    } 
    else {
        // Parent process
        printf("Parent BEFORE change: PID %d, child PID %d, x = %d\n", getpid(), rc, x);
        
        x = 300;
        
        printf("Parent AFTER change: PID %d, x = %d\n", getpid(), x);
    }

    return 0;
}