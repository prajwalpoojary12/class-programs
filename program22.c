#include <stdio.h>

int main(void)
{
    int i = 0;
    char a[100], b[50];
    printf("Enter two strings: ");
    scanf("%49s%49s", a, b);
    while (a[i] != '\0' && a[i] == b[i])
        i++;
    printf(a[i] == b[i] ? "Same\n" : "Different\n");
    return 0;
}
