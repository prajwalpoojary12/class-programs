#include <stdio.h>

int main(void)
{
    int f[40] = {0, 1}, n, i;
    printf("How many terms (1-40): ");
    scanf("%d", &n);
    for (i = 0; i < n && i < 40; i++) {
        if (i > 1) f[i] = f[i - 1] + f[i - 2];
        printf("%d ", f[i]);
    }
    printf("\n");
    return 0;
}
