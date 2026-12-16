#include <stdio.h>
#include <string.h>

int main(void)
{
    char a[100], b[50];
    printf("Enter two strings: ");
    scanf("%49s%49s", a, b);
    strcat(a, b);
    printf("Result = %s\n", a);
    return 0;
}
