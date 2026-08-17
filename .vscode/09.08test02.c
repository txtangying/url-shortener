# include <stdio.h>
int main(int argc,const char *argv[])
{
    int count = 0,i;
    for(i=0;i<100;i++)
    count = count +i;
    printf("%d\n",count);
    return 0;
}