#include <stdio.h>      // printf()
#include <sys/time.h>   // gettimeofday()

int main() {
    // We repeat many times because one measurement can be noisy.
    const int iterations = 100000;

    // These structs hold a time value:
    // tv_sec  = seconds
    // tv_usec = microseconds
    struct timeval start, end;

    // Start with a huge number so any real measured difference is smaller.
    long long min_diff_us = 1000000000LL;

    for (int i = 0; i < iterations; i++) {
        // Take first timestamp
        gettimeofday(&start, NULL);

        // Take second timestamp immediately after
        gettimeofday(&end, NULL);

        // Convert the difference into microseconds.
        // We multiply seconds by 1,000,000 because there are
        // 1,000,000 microseconds in 1 second.
        long long diff_us =
            (end.tv_sec - start.tv_sec) * 1000000LL +
            (end.tv_usec - start.tv_usec);

        // Keep the minimum observed difference.
        // Why minimum?
        // Because averages can include random noise from the OS scheduler.
        // The minimum gives us a rough lower bound on timer granularity/overhead.
        if (diff_us < min_diff_us) {
            min_diff_us = diff_us;
        }
    }

    printf("Minimum back to back gettimeofday difference: %lld microseconds\n", min_diff_us);

    return 0;
}