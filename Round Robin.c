#include "common.h"
int queue[1000],front=0,rear=0;
int inQueue[MAX] = {0};
void addArrived(int time)
{
    for(int i=0;i<n;i++)
    {
        if(!inQueue[i] && at[i]<=time)
        {
                        queue[rear++]=i;
                        inQueue[i]=1;

        }

    }

}

int main()
{
    int rem[MAX];
    int i,p,next,run,tq,completed=0,time=0;
    readInput();
    printf("Enter time quantum:");
    scanf("%d",&tq);
    for(i=0;i<n;i++)
    {
        rem[i]=bt[i];
    }
    while(completed<n)
    {
        addArrived(time);
        if(front == rear){
            next=-1;
            for(i=0;i<n;i++)
            {
                if(!inQueue[i] && (next==-1 || at[i] <at[next]))
                    next=i;
            }
            addSegment(-1,time,at[next]);
                time=at[next];
                continue;
                }
            p=queue[front++];
            if(rem[p]==bt[p])
                rt[p]=time-at[p];
            run=(rem[p]<tq)?rem[p]:tq;
            addSegment(p,time,time+run);
            time=time+run;
            rem[p]=rem[p]-run;
            addArrived(time);
            if(rem[p]>0)
                queue[rear++]=p;
            else
                {
                    ct[p]=time;
                    completed++;
                }

    }
    calculate();
    printGantt();
    printResult();
    return 0;
}
