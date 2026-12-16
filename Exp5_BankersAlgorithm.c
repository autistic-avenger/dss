#include <stdio.h>

int main(void)
{
    const int n = 5;
    const int m = 3;
    int allocation[5][3] = {
        {0, 1, 0},
        {2, 0, 0},
        {3, 0, 2},
        {2, 1, 1},
        {0, 0, 2}
    };
    int maximum[5][3] = {
        {7, 5, 3},
        {3, 2, 2},
        {9, 0, 2},
        {2, 2, 2},
        {4, 3, 3}
    };
    int available[3] = {3, 3, 2};
    int need[5][3];
    int finished[5] = {0};
    int sequence[5];
    int count = 0;

    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            need[i][j] = maximum[i][j] - allocation[i][j];

    while (count < n) {
        int progress = 0;
        for (int i = 0; i < n; i++) {
            if (finished[i]) continue;
            int can_finish = 1;
            for (int j = 0; j < m; j++)
                if (need[i][j] > available[j]) can_finish = 0;
            if (!can_finish) continue;
            sequence[count++] = i;
            for (int j = 0; j < m; j++) available[j] += allocation[i][j];
            finished[i] = 1;
            progress = 1;
        }
        if (!progress) break;
    }

    if (count != n) {
        printf("The following system is not safe\n");
        return 0;
    }
    printf("Following is the SAFE Sequence\n");
    for (int i = 0; i < n; i++) printf("P%d%s", sequence[i], i + 1 == n ? "\n" : " -> ");
    return 0;
}
