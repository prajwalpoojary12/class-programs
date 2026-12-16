#include <stdio.h>
#include <ctype.h>

int main(void)
{
    int i;
    char s[100];
    printf("Enter a string: ");
    scanf("%49s", s);
    for (i = 0; s[i] != '\0'; i++)
        putchar(toupper((unsigned char)s[i]));
    printf("\n");
    for (i = 0; s[i] != '\0'; i++)
        putchar(tolower((unsigned char)s[i]));
    printf("\n");
    return 0;
}
