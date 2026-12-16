#include <stdio.h>
#include <string.h>

int main(void)
{
    char t[100];
    char s[100];
    printf("Enter a string: ");
    scanf("%49s", s);
    strcpy(t, s);
    printf("Copy = %s\n", t);
    return 0;
}
