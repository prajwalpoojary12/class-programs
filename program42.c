#include <stdio.h>

int main(void)
{
    int a[10] = {11, 13, 15, 17};
    int *ptr;
    int i;
    ptr = a;
    for (i = 0; i < 4; i++) {
        printf("%d\t", a[i]);
        printf("%p\n", (void *)&a[i]);
        printf("%d\t", *ptr);
        printf("%p\n", (void *)ptr);
        ptr++;
    }
    return 0;
}
