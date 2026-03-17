#include <stdio.h>      // printf()
#include <unistd.h>     // read(), STDIN_FILENO
#include <sys/time.h>   // gettimeofday()

int main() {
    // We use a large number of iterations because one system call
    // is very fast, and we want total time to be large enough to measure well.
    const int iterations = 1000000;

    struct timeval start, end;

    // Take starting time before the loop
    gettimeofday(&start, NULL);

    for (int i = 0; i < iterations; i++) {
        // read() is a system call.
        //
        // STDIN_FILENO means standard input, which is file descriptor 0.
        // NULL means we are not giving a real buffer.
        // 0 means "read 0 bytes".
        //
        // Because we are reading 0 bytes, there is basically no real data transfer.
        // So this is mostly measuring the overhead of entering the kernel
        // and returning back to user mode.
        read(STDIN_FILENO, NULL, 0);
    }

    // Take ending time after the loop
    gettimeofday(&end, NULL);

    // Compute total elapsed time in microseconds
    long long total_us =
        (end.tv_sec - start.tv_sec) * 1000000LL +
        (end.tv_usec - start.tv_usec);

    // Average time per syscall
    double avg_us = (double) total_us / iterations;

    printf("Iterations: %d\n", iterations);
    printf("Total elapsed time: %lld microseconds\n", total_us);
    printf("Average cost per 0 byte read() syscall: %.6f microseconds\n", avg_us);

    return 0;
}