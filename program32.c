#include <stdio.h>

float area(float r);

int main(void)
{
    float r, x;
    printf("Enter the radius\n");
    scanf("%f", &r);
    x = area(r);
    printf("Area of circle = %f\n", x);
    return 0;
}

float area(float r)
{
    return 3.142 * r * r;
}
