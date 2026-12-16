#include <errno.h>
#include <limits.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

volatile unsigned long long counter = 0;
unsigned long long loops;

void *worker(void *arg)
{
    (void)arg;
    for (unsigned long long i = 0; i < loops; i++) counter++;
    return NULL;
}

int main(int argc, char *argv[])
{
    pthread_t first;
    pthread_t second;
    char *end;
    unsigned long long parsed;
    int result;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <loops>\n", argv[0]);
        return 1;
    }
    errno = 0;
    parsed = strtoull(argv[1], &end, 10);
    if (errno || end == argv[1] || *end != '\0' || parsed == 0 || parsed > ULLONG_MAX / 2) {
        fprintf(stderr, "Loops must be a positive integer no greater than %llu\n", ULLONG_MAX / 2);
        return 1;
    }
    loops = parsed;
    printf("Initial value: %llu\n", counter);
    result = pthread_create(&first, NULL, worker, NULL);
    if (result != 0) {
        fprintf(stderr, "pthread_create: %d\n", result);
        return 1;
    }
    result = pthread_create(&second, NULL, worker, NULL);
    if (result != 0) {
        fprintf(stderr, "pthread_create: %d\n", result);
        pthread_join(first, NULL);
        return 1;
    }
    result = pthread_join(first, NULL);
    if (result != 0) {
        fprintf(stderr, "pthread_join: %d\n", result);
        pthread_join(second, NULL);
        return 1;
    }
    result = pthread_join(second, NULL);
    if (result != 0) {
        fprintf(stderr, "pthread_join: %d\n", result);
        return 1;
    }
    printf("Final value: %llu\n", counter);
    return 0;
}
