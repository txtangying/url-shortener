#include <stdio.h>
int main(int argc,const char*argv[])
{
    int i,n,count=0;
    scanf("%d",&n);
    for(i=0;i<n;i++)
    {
        count=count+i;
    }
    printf("%d\n",count);
    return 0;
}