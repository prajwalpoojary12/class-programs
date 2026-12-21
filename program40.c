#include <stdio.h>

int largest(int a[20], int n);

int main(void)
{
    int a[20], n, i, max;
    printf("Enter the value of n\n");
    scanf("%d", &n);
    printf("Enter %d values\n", n);
    for (i = 0; i < n; i++)
        scanf("%d", &a[i]);
    max = largest(a, n);
    printf("Largest element in array = %d\n", max);
    return 0;
}

int largest(int a[20], int n)
{
    int max, i;
    max = a[0];
    for (i = 1; i < n; i++) {
        if (a[i] > max)
            max = a[i];
    }
    return max;
}
