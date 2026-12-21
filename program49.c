#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int *ptr;
    int n, i;
    printf("Enter number of elements: ");
    scanf("%d", &n);
    ptr = (int *)malloc(n * sizeof(int));
    if (ptr == NULL) {
        printf("Memory not allocated.\n");
        exit(0);
    }
    printf("Memory successfully allocated using malloc.\n");
    for (i = 0; i < n; ++i)
        ptr[i] = i + 1;
    printf("The elements of the array are: ");
    for (i = 0; i < n; ++i)
        printf("%d, ", ptr[i]);
    printf("\n");
    free(ptr);
    return 0;
}
