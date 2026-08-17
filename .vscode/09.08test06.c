#include <stdio.h>
int main(int argc,const char argv[])
{
    int s=0,i=0,n;
    scanf("%d",&n);
    while(i<n)
    {
        s=s+i;i++;
    }
    printf("%d\n",s);
    return 0;
}