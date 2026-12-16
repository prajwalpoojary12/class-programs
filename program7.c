#include <stdio.h>

int main(void)
{
    int a[100], n, i, even = 0, odd = 0;
    printf("Enter number of elements: ");
    scanf("%d", &n);
    printf("Enter the elements: ");
    for (i = 0; i < n; i++)
        scanf("%d", &a[i]);
    for (i = 0; i < n; i++) {
        if (a[i] % 2 == 0) even += a[i];
        else odd += a[i];
    }
    printf("All = %d, Even = %d, Odd = %d\n", even + odd, even, odd);
    return 0;
}
