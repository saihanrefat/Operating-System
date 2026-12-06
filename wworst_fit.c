#include<stdio.h>
int main()
{
    int m,n;
    int process[20],hole[20],allocation[20];
    printf("Enter number of process:");
    scanf("%d",&n);
    printf("Enter  process sizes:");
    for(int i=0;i<n;i++)
    {
        scanf("%d",&process[i]);
    }
    printf("Enter number of hole:");
    scanf("%d",&m);
    printf("Enter  hole sizes:");
    for(int i=0;i<m;i++)
    {
        scanf("%d",&hole[i]);
    }
    for(int i=0;i<n;i++)
    {
        int bestIn=-1;
        allocation[i]=-1;
        for(int j=0;j<m;j++)
        {
            if(hole[j]>=process[i])
            {
                if(bestIn==-1 || hole[j]>hole[bestIn])
                {
                    bestIn=j;
                }
            }
        }
        if(bestIn !=-1)
        {
            allocation[i]=bestIn;
            hole[bestIn]-=process[i];
        }
    }
    printf("Process\tSize\tHole No\n");
    for(int i=0;i<n;i++)
    {
        printf("P%d,\t %d",i+1,process[i]);
        if(allocation[i]!=-1)
    {
        printf("\tH%d\n",allocation[i]+1);
    }
    else
        printf("Not Allocated\n");
    }
 int totalFree=0;
 printf("Total remaining:\n");
 for(int i=0;i<m;i++)
 {
     printf("%d  ",hole[i]);
     totalFree+=hole[i];
 }
  printf("\nTotal available space: %d\n",totalFree);
  for(int i=0;i<m;i++)
  {
      if(allocation[i]==-1 && process[i]<=totalFree)
      {
          printf("P%d has fragmentation",i+1);
      }
  }
}

