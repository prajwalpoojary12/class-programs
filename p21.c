#include<stdio.h>
void main()
{
int marks;
printf("enter the marks");
scanf("%d",&marks);
if(marks>90)
printf("student got distinction");
else if (marks>80)
printf("student got first class");
else if(marks>70)
printf("student got second class");
else if (marks>60)
printf("student got third class ");
else if (marks>50)
printf("student  pass ");
else
printf("student fail");
}
