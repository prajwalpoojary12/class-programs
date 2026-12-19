#include<stdio.h>
void main()
{
FILE*fp1,*fp2;
char source[50],target[50];
int ch;
printf("enter the source file name :");
scanf("%s",source);
printf("enter the target file name :)"
scanf("%s",target);
fp1=fopen(source,"r");
if(fp1==null)
{
printf("source file cannot be opened");
return;
}
fp2=fopen(target,"w");
if(fp2==null)
{
printf("target file cannot be created ");
fclose(fp1);
return;
}
while((ch=fget(fp1)!=EOF)
{
fputc(ch,fp2);
}
printf("\nfile copied successfully");
fclose(fp1);
fclose(fp2);
}
