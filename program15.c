#include <stdio.h>

int main(void)
{
    int a[20][20], b[20][20], m, n, i, j;
    printf("Enter rows and columns: ");
    scanf("%d%d", &m, &n);
    printf("Enter matrix A: ");
    for (i = 0; i < m; i++)
        for (j = 0; j < n; j++)
            scanf("%d", &a[i][j]);
    printf("Enter matrix B: ");
    for (i = 0; i < m; i++)
        for (j = 0; j < n; j++)
            scanf("%d", &b[i][j]);
    for (i = 0; i < m; i++) {
        for (j = 0; j < n; j++)
            printf("%d\t", a[i][j] + b[i][j]);
        printf("\n");
    }
    return 0;
}
