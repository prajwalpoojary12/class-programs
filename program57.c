#include <stdio.h>

struct complex {
    int real;
    int img;
};

int main(void)
{
    struct complex a, b, c;
    printf("Enter the First Complex Number\n");
    printf("Enter the real part:");
    scanf("%d", &a.real);
    printf("Enter the imaginary part:");
    scanf("%d", &a.img);
    printf("Enter the Second Complex Number\n");
    printf("Enter the real part:");
    scanf("%d", &b.real);
    printf("Enter the imaginary part:");
    scanf("%d", &b.img);
    c.real = a.real + b.real;
    c.img = a.img + b.img;
    if (c.img >= 0)
        printf("Sum of two Complex Number = %d+i%d\n", c.real, c.img);
    else
        printf("Sum of two Complex Number = %d%di\n", c.real, c.img);
    return 0;
}
