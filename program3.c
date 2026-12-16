#include <stdio.h>

int main(void)
{
    int a[100], n, i;
    printf("Enter n: ");
    scanf("%d", &n);
    for (i = 0; i < n; i++) {
        a[i] = i + 1;
        printf("a[%d] = %d\n", i, a[i]);
    }
    return 0;
}
