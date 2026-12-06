#include "common.h"

int main()
{
    int order[MAX], i, j, temp, p, time = 0;

    readInput();

    // Step 1: sort process numbers by arrival time (bubble sort)
    for (i = 0; i < n; i++) order[i] = i;
    for (i = 0; i < n - 1; i++)
        for (j = 0; j < n - i - 1; j++)
            if (at[order[j]] > at[order[j + 1]]) {
                temp = order[j];
                order[j] = order[j + 1];
                order[j + 1] = temp;
            }

    // Step 2: run the processes one by one in that order
    for (i = 0; i < n; i++) {
        p = order[i];
        if (time < at[p]) {              // CPU waits for p to arrive
            addSegment(-1, time, at[p]);
            time = at[p];
        }
        rt[p] = time - at[p];            // time of first CPU use
        addSegment(p, time, time + bt[p]);
        time = time + bt[p];
        ct[p] = time;                    // completion time
    }

    calculate();
    printGantt();
    printResult();
    return 0;
}

