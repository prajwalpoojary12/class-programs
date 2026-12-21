#include <stdio.h>

int main(void)
{
    int number[4] = {50, 60, 70, 80};
    int *p;
    p = number;
    printf("Address of p is %p\n", (void *)p);
    p = p + 3;
    printf("After adding 3: address of p is %p\n", (void *)p);
    printf("Value at p is %d\n", *p);
    p = p - 2;
    printf("After subtracting 2: value at p is %d\n", *p);
    return 0;
}
