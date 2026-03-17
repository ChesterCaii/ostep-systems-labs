#include <stdio.h>      // printf(), perror()
#include <stdlib.h>     // exit()
#include <unistd.h>     // pipe(), fork(), read(), write()
#include <sys/time.h>   // gettimeofday()
#include <sys/wait.h>   // wait()

int main() {
    // pipe1 will be used from parent -> child
    // pipe2 will be used from child -> parent
    int pipe1[2];
    int pipe2[2];

    // pipe(fd_array) creates a pipe.
    // fd_array[0] is the read end
    // fd_array[1] is the write end
    if (pipe(pipe1) == -1) {
        perror("pipe1 failed");
        exit(1);
    }

    if (pipe(pipe2) == -1) {
        perror("pipe2 failed");
        exit(1);
    }

    // fork() creates a new process.
    // Return values:
    // < 0 : failure
    // = 0 : we are in the child
    // > 0 : we are in the parent, and the return value is the child's PID
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork failed");
        exit(1);
    }

    const int iterations = 10000;
    char byte = 'x';   // just a tiny piece of data to send through the pipes

    if (pid == 0) {
        // --------------------------
        // CHILD PROCESS
        // --------------------------

        // Close pipe ends the child does not use.
        // Child reads from pipe1[0] and writes to pipe2[1].
        close(pipe1[1]); // child does not write to pipe1
        close(pipe2[0]); // child does not read from pipe2

        for (int i = 0; i < iterations; i++) {
            // Wait for parent to send 1 byte through pipe1
            if (read(pipe1[0], &byte, 1) != 1) {
                perror("child read failed");
                exit(1);
            }

            // Send 1 byte back to parent through pipe2
            if (write(pipe2[1], &byte, 1) != 1) {
                perror("child write failed");
                exit(1);
            }
        }

        // Close the ends the child used
        close(pipe1[0]);
        close(pipe2[1]);

        exit(0);
    } else {
        // --------------------------
        // PARENT PROCESS
        // --------------------------

        // Close pipe ends the parent does not use.
        // Parent writes to pipe1[1] and reads from pipe2[0].
        close(pipe1[0]); // parent does not read from pipe1
        close(pipe2[1]); // parent does not write to pipe2

        struct timeval start, end;

        // Start timing before the ping pong loop
        gettimeofday(&start, NULL);

        for (int i = 0; i < iterations; i++) {
            // Send 1 byte to child
            if (write(pipe1[1], &byte, 1) != 1) {
                perror("parent write failed");
                exit(1);
            }

            // Wait to receive 1 byte back from child
            if (read(pipe2[0], &byte, 1) != 1) {
                perror("parent read failed");
                exit(1);
            }
        }

        // Stop timing after the loop
        gettimeofday(&end, NULL);

        // Wait for child process to finish
        wait(NULL);

        // Close the ends the parent used
        close(pipe1[1]);
        close(pipe2[0]);

        // Total elapsed time in microseconds
        long long total_us =
            (end.tv_sec - start.tv_sec) * 1000000LL +
            (end.tv_usec - start.tv_usec);

        // Average time for one full round trip:
        // parent -> child -> parent
        double avg_round_trip_us = (double) total_us / iterations;

        printf("Iterations: %d\n", iterations);
        printf("Total elapsed time: %lld microseconds\n", total_us);
        printf("Average round trip pipe exchange: %.6f microseconds\n", avg_round_trip_us);

        // Important note:
        // This is NOT a perfectly pure context switch measurement.
        // It includes:
        // - pipe read/write overhead
        // - scheduler overhead
        // - blocking/unblocking overhead
        // - context switch overhead
        //
        // So it is best described as an estimate related to context switching.
        return 0;
    }
}