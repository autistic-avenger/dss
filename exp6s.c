#include <stdio.h>

int main() {
    int memory, block, n;
    int blocks, allocated = 0;
    int internal = 0, external;
    int process[100];

    printf("Enter total memory size: ");
    scanf("%d", & memory);

    printf("Enter block size: ");
    scanf("%d", & block);

    blocks = memory / block;
    external = memory % block;

    printf("\nNumber of blocks available = %d", blocks);

    printf("\n\nEnter number of processes: ");
    scanf("%d", & n);

    for (int i = 0; i < n; i++) {
        printf("Enter memory required for process P%d: ", i + 1);
        scanf("%d", & process[i]);
    }

    printf("\nPROCESS\tREQUIRED\tALLOCATED\tINTERNAL FRAGMENTATION");

    for (int i = 0; i < n; i++) {
        printf("\nP%d\t%d", i + 1, process[i]);

        if (blocks > allocated && process[i] <= block) {
            printf("\t\tYES\t\t%d", block - process[i]);
            internal = internal + (block - process[i]);
            allocated++;

        } else {
            printf("\t\tNO\t\t---");
        }

        printf("\nTotal Internal Fragmentation = %d", internal);
    }

    printf("\n\nTotal Internal Fragmentation = %d Bytes", internal);
    printf("\nTotal External Fragmentation = %d Bytes\n", external);

    return 0;
}
