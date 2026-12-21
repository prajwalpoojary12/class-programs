#include <stdio.h>

int main(void)
{
    int *ptr;
    int x = 22;
    printf("Address of x = %p\n", (void *)&x);
    printf("Content of x = %d\n", x);
    ptr = &x;
    printf("Address stored in pointer = %p\n", (void *)ptr);
    printf("Content of pointer = %d\n", *ptr);
    return 0;
}
