#include <stdio.h>
#include <stdlib.h>

static int read_nonnegative(const char *prompt, int *value)
{
    char line[128];
    char *end;
    long parsed;
    printf("%s", prompt);
    if (fgets(line, sizeof(line), stdin) == NULL) return 0;
    parsed = strtol(line, &end, 10);
    if (end == line || (*end != '\n' && *end != '\0') || parsed < 0 || parsed > 2147483647L) return 0;
    *value = (int)parsed;
    return 1;
}

int main(void)
{
    int memory_size;
    int block_size;
    int process_count;
    int blocks;
    int external_fragmentation;
    int internal_fragmentation = 0;
    int allocated_blocks = 0;
    int *requirements;

    if (!read_nonnegative("Enter the total memory available (in Bytes) -- ", &memory_size) || memory_size == 0 ||
        !read_nonnegative("Enter the block size (in Bytes) -- ", &block_size) || block_size == 0 ||
        !read_nonnegative("\nEnter the number of processes -- ", &process_count)) {
        fprintf(stderr, "Enter valid nonnegative integers; memory and block size must be positive.\n");
        return 1;
    }
    if (process_count > 100000) {
        fprintf(stderr, "The process count is too large.\n");
        return 1;
    }
    requirements = calloc((size_t)process_count, sizeof(*requirements));
    if (process_count > 0 && requirements == NULL) {
        perror("calloc");
        return 1;
    }
    for (int i = 0; i < process_count; i++) {
        char prompt[96];
        snprintf(prompt, sizeof(prompt), "Enter memory required for process %d (in Bytes) -- ", i + 1);
        if (!read_nonnegative(prompt, &requirements[i])) {
            fprintf(stderr, "Enter a valid nonnegative integer.\n");
            free(requirements);
            return 1;
        }
    }

    blocks = memory_size / block_size;
    external_fragmentation = memory_size - blocks * block_size;
    printf("\nNo. of Blocks available in memory -- %d", blocks);
    printf("\n\nPROCESS\tMEMORY REQUIRED\tALLOCATED\tINTERNAL FRAGMENTATION");
    for (int i = 0; i < process_count; i++) {
        printf("\nP%d\t%d", i + 1, requirements[i]);
        if (allocated_blocks >= blocks) {
            printf("\t\tNO\t\t---");
            continue;
        }
        if (requirements[i] > block_size) {
            printf("\t\tNO\t\t---");
            continue;
        }
        printf("\t\tYES\t\t%d", block_size - requirements[i]);
        internal_fragmentation += block_size - requirements[i];
        allocated_blocks++;
    }
    if (process_count > blocks) printf("\n\nMemory is Full, Remaining Processes cannot be accommodated.");
    printf("\n\nTotal Internal Fragmentation = %d Bytes", internal_fragmentation);
    printf("\nTotal External Fragmentation = %d Bytes\n", external_fragmentation);
    free(requirements);
    return 0;
}
