#include <stdio.h>

int main(void)
{
    int i = 0, j = 0;
    char a[100], b[50];
    printf("Enter two strings: ");
    scanf("%49s%49s", a, b);
    while (a[i] != '\0')
        i++;
    while ((a[i++] = b[j++]) != '\0')
        ;
    printf("Result = %s\n", a);
    return 0;
}
