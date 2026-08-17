#include <stdio.h>
int main()
{
    int sign=1;
    double mu=2.0,sum=1.0,zheng;
    {
        sign=-sign;
        zheng=sign/mu;
        sum=sum+zheng;
        mu=mu+1;
    }
    printf("%f \n",sum);
    return 0;
}