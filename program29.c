#include <stdio.h>
#include <string.h>

int main(void)
{
    char r[100];
    int i, len;
    char s[100];
    printf("Enter a string: ");
    scanf("%49s", s);
    len = strlen(s);
    for (i = 0; i < len; i++)
        r[i] = s[len - 1 - i];
    r[len] = '\0';
    printf(strcmp(s, r) == 0 ? "Palindrome\n" : "Not a palindrome\n");
    return 0;
}
