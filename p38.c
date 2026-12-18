#include<stdio.h>
int main()
{
int a[20],sum=0,esum=0,osum=0,n,i;
printf("enter the array size :");
scanf("%d",&n);
printf("enter the array elements \n");
for(i=0;i<n;i++)
{
scanf("%d",&a[i]);
}
for(i=0;i<n;i++)
{
sum=sum+a[i];



