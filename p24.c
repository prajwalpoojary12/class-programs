#include<stdio.h>
void main()
{
int i=1,fact=1,n;
printf("enter the number");
scanf("%d",&n);
for(i=1;i<n;)
{
fact=fact*i;
i++;
}
printf("factorial is=%d",fact);
}
