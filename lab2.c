#include<math.h>
#include<stdio.h>
void main ()
{
int x1,y1,x2,y2,dist,ans;
printf("input the values for x1,y1,x2,y2");
scanf("%d%d%d%d",&x1,&y1,&x2,&y2);
dist=((x2-x1)*(x2-x1))+((y2-y1)*(y2-y1));
printf("distance is =%d",dist);
ans=sqrt(dist);
printf("answer is=%d",ans);
}


