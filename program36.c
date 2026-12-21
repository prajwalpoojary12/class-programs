#include <stdio.h>

void sum(void);

int main(void)
{
    sum();
    return 0;
}

void sum(void)
{
    int a, b, x;
    printf("Enter two numbers\n");
    scanf("%d%d", &a, &b);
    x = a + b;
    printf("Result = %d\n", x);
}
