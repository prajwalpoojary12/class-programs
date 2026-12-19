#include<stdio.h>
void main()
{
int length,width,a,b,rem;
printf("enter the length of the floor in cm:");
scanf("%d",&length);
printf("enter the width of the floor in cm:");
scanf("%d",&width);
a=length;
b=width;
while(b!=0)
{
rem=a%b;
a=b;
b=rem;
}
printf("largest possible square tile size =%d cm\n",a);
}
