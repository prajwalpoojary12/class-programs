#include <stdio.h>
void main()
{
int n,i,j;
printf("enter the number of rows");
scanf("%d",&n);
for(i=n;i>=1;i--)
{
for(j=1;j<=i;j++)
{
printf("%d\t",i);
}
printf("\n");
}
}
