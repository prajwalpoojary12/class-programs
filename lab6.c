#include<stdio.h>
#include<stdlib.h>
#include<math.h>
void main()
{
float a,b,c ,det,root1,root2,real,img;
printf("enter the coefficient");
scanf("%f%f%f",&a,&b,&c);
if(a==0)
{
printf("root are not possible");
exit(0);
}
det=b*b-4*a*c;
if(det>0)
{
printf("roots are real & distinct");
root1=((-b)+sqrt(det))/(2*a);
root2=((-b)-sqrt(det))/(2*a);
printf("root1=%f",root1);
printf("root2=%f",root2);
}
else if(det==0)
{
printf("roots are real & equal");
root1=(-b)/(2*a);
root2=(-b)/(2*a);
printf("root1=%f",root1);
printf("root2=%f",root2);
}
else
{
printf("roots are complex & imaginary");
real=(-b)/(2*a);
img=(sqrt(fabs(det)))/(2*a);
printf("root1=%f+i%f",real,img);
printf("root2=%f-i%f",real,img);
}
}

