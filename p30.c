#include<stdio.h>
void main()
{
int a[10],n,i;
printf("enter the number of elements");
scanf("%d",&n);
printf("enter the array elements");
for(i=0;i<n;i++)
{
scanf("%d",&a[i]);
}
printf("the array element are");
for(i=0;i<n;i++)
{
printf("%d\t",a[i]);
}
}

