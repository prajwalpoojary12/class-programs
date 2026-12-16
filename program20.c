#include <stdio.h>

int main(void)
{
    int len = 0;
    char s[100];
    printf("Enter a string: ");
    scanf("%49s", s);
    while (s[len] != '\0')
        len++;
    printf("Length = %d\n", len);
    return 0;
}
