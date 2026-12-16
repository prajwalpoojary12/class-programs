#include <stdio.h>

int main(void)
{
    int i, a[5] = {10, 20, 30, 40, 50};
    for (i = 0; i < 5; i++)
        printf("a[%d] = %d\n", i, a[i]);
    return 0;
}
