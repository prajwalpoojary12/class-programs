#include<stdio.h>
int prime(int n)
{
int i;
if(n<=1)
return 0;
for(i=2;i<=n/i;i++)
{
if(n%i==0)
return 0;
}
return 1;
}
void main()
{
int key,res;
printf("enter the numeric key:");
scanf("%d",&key);
res=prime(key);
if(res==1)
printf("%d is a prime number(valid key)",key);
else
printf("%d is not a prime number ( invalid key)",key);
}
