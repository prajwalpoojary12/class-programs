#include<stdio.h>
struct participant
{
char name[50];
int id;
float marks;
};
void main()
{
struct participant p[50];
int n, i;
float sum=0,avg;
printf("enter number of participants :");
scanf("%d",&n);
for(i=0;i<n;i++)
{
printf("\n enter details of participant %d\n",i+1);
printf("enter name:");
scanf("%s",p[i].name);
printf("enter the enrollment ID:");
scanf("%d",&p[i].id);
printf("enter the exam score :");
scanf("%f",&p[i].marks);
sum=sum+p[i].marks;
}
avg=sum/n;
printf("\n batch average score =%0.2f\n",avg);
printf("\n participants eligible for distinction :");
printf("name \t\tenrollment ID\tscore\n");
for(i=0;i<n;i++)
{
if(p[i].marks>avg)
{
printf("%s\t\t%d\t\t%.2f\n",p[i].name,p[i].id,p[i].marks);
}
}
}

