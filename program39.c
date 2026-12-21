#include <stdio.h>

void swap(int *a, int *b);

int main(void)
{
    int a, b;
    printf("Enter two numbers\n");
    scanf("%d%d", &a, &b);
    printf("Before swapping\n a=%d\t b=%d\n", a, b);
    swap(&a, &b);
    printf("After swapping\n a=%d\t b=%d\n", a, b);
    return 0;
}

void swap(int *a, int *b)
{
    int temp;
    temp = *a;
    *a = *b;
    *b = temp;
}
