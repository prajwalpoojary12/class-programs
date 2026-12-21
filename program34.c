#include <stdio.h>

void sum(int a, int b);

int main(void)
{
    int a, b;
    printf("Enter two numbers\n");
    scanf("%d%d", &a, &b);
    sum(a, b);
    return 0;
}

void sum(int a, int b)
{
    int x;
    x = a + b;
    printf("Result = %d\n", x);
}
