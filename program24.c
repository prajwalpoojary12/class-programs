#include <stdio.h>

int main(void)
{
    char t[100];
    int i = 0;
    char s[100];
    printf("Enter a string: ");
    scanf("%49s", s);
    while ((t[i] = s[i]) != '\0')
        i++;
    printf("Copy = %s\n", t);
    return 0;
}
