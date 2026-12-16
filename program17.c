#include <stdio.h>

int main(void)
{
    int a[20][20], b[20][20], m, n, p, q, i, j, k, sum;
    printf("Rows and columns of A: ");
    scanf("%d%d", &m, &n);
    printf("Rows and columns of B: ");
    scanf("%d%d", &p, &q);
    if (n != p) {
        printf("Multiplication not possible\n");
        return 0;
    }
    printf("Enter matrix A: ");
    for (i = 0; i < m; i++)
        for (j = 0; j < n; j++)
            scanf("%d", &a[i][j]);
    printf("Enter matrix B: ");
    for (i = 0; i < p; i++)
        for (j = 0; j < q; j++)
            scanf("%d", &b[i][j]);
    for (i = 0; i < m; i++) {
        for (j = 0; j < q; j++) {
            sum = 0;
            for (k = 0; k < n; k++)
                sum += a[i][k] * b[k][j];
            printf("%d\t", sum);
        }
        printf("\n");
    }
    return 0;
}
