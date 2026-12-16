#include <stdio.h>

int main(void)
{
    char s[50][50];
    int n, i;
    printf("How many names: ");
    scanf("%d", &n);
    for (i = 0; i < n; i++)
        scanf("%49s", s[i]);
    for (i = 0; i < n; i++)
        printf("%s\n", s[i]);
    return 0;
}
