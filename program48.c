#include <stdio.h>

int main(void)
{
    int var = 777;
    int *ptr2;
    int **ptr1;
    ptr2 = &var;
    ptr1 = &ptr2;
    printf("value of var = %d\n", var);
    printf("value of var using single pointer = %d\n", *ptr2);
    printf("value of var using double pointer = %d\n", **ptr1);
    return 0;
}
