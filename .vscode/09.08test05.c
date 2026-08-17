#include<stdio.h>
int main(int argc,const char*argv[])
{
    int i,sum=0,n=100;
    for(i=0;i<n;i++)
    {
        sum=sum+i;
    }
    printf("%d\n",sum);
    return 0;
}