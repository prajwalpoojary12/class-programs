#include <stdio.h>

int main(void)
{
    int a[20][20], m, n, i, j;
    printf("Enter rows and columns: ");
    scanf("%d%d", &m, &n);
    printf("Enter matrix A: ");
    for (i = 0; i < m; i++)
        for (j = 0; j < n; j++)
            scanf("%d", &a[i][j]);
    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++)
            printf("%d\t", a[j][i]);
        printf("\n");
    }
    return 0;
}
