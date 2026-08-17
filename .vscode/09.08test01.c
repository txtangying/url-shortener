# include <stdio.h>
int main(int argc,const char*argv[])
{
    int a,b,c,x;
    scanf("%d\n%d\n%d",&a,&b,&c);
    if(a>b)
    x=a;
    else
    x=b;
    if(x>c)
    printf("%d\n",x);
    else
    printf("%d\n",c);
    return 0;
}