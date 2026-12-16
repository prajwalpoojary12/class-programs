#include <stdio.h>

int main(void)
{
    int a[100], n, i, big = 0, small = 0;
    printf("Enter number of elements: ");
    scanf("%d", &n);
    printf("Enter the elements: ");
    for (i = 0; i < n; i++)
        scanf("%d", &a[i]);
    for (i = 1; i < n; i++) {
        if (a[i] > a[big]) big = i;
        if (a[i] < a[small]) small = i;
    }
    printf("Smallest %d at %d\n", a[small], small);
    printf("Largest %d at %d\n", a[big], big);
    return 0;
}
