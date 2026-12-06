#include<stdio.h>

#define MAX 20
int n;
int at[MAX],bt[MAX],pr[MAX];
int ct[MAX],tat[MAX],wt[MAX],rt[MAX];

int usePriority=0;

int segPid[500],segStart[500],segEnd[500],segCount=0;

void readInput()
{
    printf("Enter number of process: ");
    scanf("%d",&n);
    for(int i=0;i<n;i++)
    {
        if(usePriority)
        {
            printf("Enter Priority, at, bt and of P%d: ",i+1);
            scanf("%d %d %d",&pr[i],&at[i],&bt[i]);
        }
        else
        {
            printf("Enter at and bt of P%d: ",i+1);
            scanf("%d %d",&at[i],&bt[i]);

        }
    }
}

void addSegment(int pid,int start,int end)
{
    int last=segCount-1;
    if(last>=0 && segPid[last]==pid && segEnd[last]==start)
        segEnd[last]=end;
    else
    {
        segPid[segCount]=pid;
        segStart[segCount]=start;
        segEnd[segCount]=end;
        segCount++;
    }
}

void calculate()
{
    for(int i=0;i<n;i++)
    {
        tat[i]=ct[i]-at[i];
        wt[i]=tat[i]-bt[i];
    }
}

void printGantt()
{
    printf("\n Gantt Chart:\n");
    for(int i=0;i<segCount;i++)
    {
        if(segPid[i]==-1 )
            printf("|Idle");
        else
            printf("|P%-4d",segPid[i]+1);
    }
    printf("|\n");
    for(int i=0; i<segCount;i++)
    {
        printf("%-6d",segStart[i]);
    }
    printf("%d\n",segEnd[segCount-1]);

}

void printResult()
{
    float sumTat=0,sumWt=0,sumRt=0;
    printf("\n AT    BT    ");
    if(usePriority)
        printf("PR    ");
    printf("CT    TAT    WT    RT\n");
    for(int i=0;i<n;i++)
    {
        printf("\nP%-4d %-4d %-4d",i+1,at[i],bt[i]);
        if(usePriority)
        {
            printf("%-4d",pr[i]);
        }
        printf("%-4d %-4d %-4d %-4d",ct[i],tat[i],wt[i],rt[i]);
        sumTat+=tat[i];
        sumWt+=wt[i];
        sumRt+=rt[i];
    }
    printf("\nAverage Turnaround Time=%.2f\n",sumTat/n);
    printf("\nAverage Waiting Time=%.2f\n",sumWt/n);
    printf("\nAverage Waiting Time=%.2f\n",sumRt/n);

}
