#include <stdio.h>

int main(void)
{
    int a[100], b[100], n, i;
    printf("Enter number of elements: ");
    scanf("%d", &n);
    printf("Enter the elements: ");
    for (i = 0; i < n; i++)
        scanf("%d", &a[i]);
    printf("Enter second array: ");
    for (i = 0; i < n; i++)
        scanf("%d", &b[i]);
    for (i = 0; i < n; i++)
        printf("%d ", a[i] + b[i]);
    printf("\n");
    return 0;
}
