#include<stdio.h>
#include<math.h>
#define pi 3.142
void main()
{
int degree,i;
float x,num,den,term,sum=0;
printf("enter the values of degrees:");
scanf("%d",&degree);
x=(degree*pi)/180;
num=x;
den=1;
i=2;
do
{
term=num/den;
sum=sum+term;
num=-num*x*x;
den=den*i*(i+1);
i=i+1;
}
while(fabs(term)>0.000001);
printf("sin(%d)=%0.2f without using library function\n",degree,sum);
printf("sin(%d)=%0.2f using library function \n",degree,sin(x));
}
