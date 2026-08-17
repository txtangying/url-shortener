#include <stdio.h>
int main()
{
    int a,n,i;
    long long t=0,s=0;
    a=2;
    scanf("%d",&n);
    for(i=1;i<=n;i++)
    {
        t=t*10+a;
        s=s+t;
        printf("%d",t);
        if(i<n)
        {
            printf("+");
        }
    }
    printf("=%5d\n",s);
    return 0;
}