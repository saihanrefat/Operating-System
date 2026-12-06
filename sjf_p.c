#include "common.h"

int main()
{
    int rem[MAX];                        // remaining burst time
    int i, p, completed = 0, time = 0;

    readInput();
    for (i = 0; i < n; i++) rem[i] = bt[i];

    while (completed < n) {
        // Every time unit: pick the arrived process with the
        // smallest REMAINING time
        p = -1;
        for (i = 0; i < n; i++)
            if (rem[i] > 0 && at[i] <= time)
                if (p == -1 || rem[i] < rem[p])
                    p = i;

        if (p == -1) {                   // nobody has arrived yet
            addSegment(-1, time, time + 1);
            time++;
            continue;
        }

        if (rem[p] == bt[p])             // running for the first time
            rt[p] = time - at[p];

        addSegment(p, time, time + 1);   // run p for 1 time unit
        rem[p]--;
        time++;

        if (rem[p] == 0) {               // p has finished
            ct[p] = time;
            completed++;
        }
    }

    calculate();
    printGantt();
    printResult();
    return 0;
}

