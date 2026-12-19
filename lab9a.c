#include<stdio.h>
#include<string.h>
void main()
{
char name [50][50],temp[50];
int n,i,j;
printf("enter the number of students:");
scanf("%d",&n);
printf("enter the student names :");
for(i=0;i<n;i++)
{
scanf("%s",name[i]);
}
for(i=1;i<n;i++)
{
for(j=0;j<n-i;j++)
{
if(strcmp(name[j],name[j+1])>0)
{
strcpy(temp,name[j]);
strcpy(name[j],name[j+1]);
strcpy(name[j+1],temp);
}
}
}
printf("\nstudent names in alphabetical order :\n");
for(i=0;i<n;i++)
{
printf("%s\n",name[i]);
}
}

