#include<stdio.h>
int main()
{
    int m,n;
    int hole[20],process[20],allocation[20];
    int totalFree=0;
    printf("Number of holes:");
    scanf("%d",&m);
    printf("Hole sizes:");
    for(int j=0;j<m;j++)
        scanf("%d",&hole[j]);
    printf("Number of process:");
    scanf("%d",&n);
    printf("process sizes:");
    for(int i=0;i<n;i++)
        scanf("%d",&process[i]);
    for(int i=0;i<n;i++)
    {
        allocation[i]=-1;
        for(int j=0;j<m;j++)
        {
            if(hole[j]>=process[i])
            {
                allocation[i]=j;
                hole[j]-=process[i];
                break;
            }
        }

    }

    printf("Process\t Size\t Hole\n");
    for(int i=0;i<n;i++)
    {
        printf("P%d\t%d\t", i+1, process[i]);

        if(allocation[i] != -1)
            printf("H%d\n", allocation[i]+1);
        else
            printf("Not Allocated\n");
    }

    printf("Remaining Hole size:\n");
    for(int j=0; j<m; j++)
    {
    printf("H%d = %d\n",j+1,hole[j]);
    totalFree += hole[j];
    }
    printf("\nTotal free memory: %d\n", totalFree);
     for (int i = 0; i < n; i++) {
        if (allocation[i] == -1 && process[i] <= totalFree)
            printf("P%d must wait: External Fragmentation\n", i + 1);
    }
    return 0;
}
