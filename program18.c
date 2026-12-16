#include <stdio.h>

int main(void)
{
    char s[100];
    printf("Enter a string: ");
    scanf("%49s", s);
    printf("You entered %s\n", s);
    return 0;
}
