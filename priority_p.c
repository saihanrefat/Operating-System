#include"common.h"
int main()
{
    int rem[MAX];
    int i,p,completed=0,time=0;
    usePriority=1;
    readInput();
    for(i=0;i<n;i++)
    {
        rem[i]=bt[i];
    }
    while(completed<n)
    {
        p=-1;
        for(i=0;i<n;i++)
        {
            if(rem[i]>0 && at[i]<=time)
            {
                if(p==-1 || pr[i]>pr[p])
                {
                    p=i;
                }
            }
        }
        if(p==-1)
        {
            addSegment(-1,time,time+1);
            time++;
            continue;
        }
        if(rem[p]==bt[p])
        {
            rt[p]=time-at[p];
        }
        addSegment(p,time,time+1);
        rem[p]--;
        time++;
        if(rem[p]==0)
        {
            ct[p]=time;
            completed++;

        }
    }
    calculate();
    printGantt();
    printResult();
}
