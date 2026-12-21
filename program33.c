#include <stdio.h>

int add(int a, int b);

int main(void)
{
    int a, b, sum;
    printf("Enter two numbers\n");
    scanf("%d%d", &a, &b);
    sum = add(a, b);
    printf("The sum of two numbers = %d\n", sum);
    return 0;
}

int add(int a, int b)
{
    int sum;
    sum = a + b;
    return sum;
}
