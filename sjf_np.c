#include "common.h"

int main()
{
    int done[MAX] = {0};
    int i, p, completed = 0, time = 0;

    readInput();

    while (completed < n) {
        // Pick the arrived, unfinished process with smallest burst
        p = -1;
        for (i = 0; i < n; i++)
            if (!done[i] && at[i] <= time)
                if (p == -1 || bt[i] < bt[p])
                    p = i;

        if (p == -1) {                   // nobody has arrived yet
            addSegment(-1, time, time + 1);
            time++;
            continue;
        }

        // Run the chosen process until it finishes (no interruption)
        rt[p] = time - at[p];
        addSegment(p, time, time + bt[p]);
        time = time + bt[p];
        ct[p] = time;
        done[p] = 1;
        completed++;
    }

    calculate();
    printGantt();
    printResult();
    return 0;
}

