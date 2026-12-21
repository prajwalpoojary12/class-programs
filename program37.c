#include <stdio.h>

int perimeter(int x, int y);

int main(void)
{
    int l, b, p;
    printf("Enter length and breadth\n");
    scanf("%d%d", &l, &b);
    p = perimeter(l, b);
    printf("Perimeter of rectangle = %d\n", p);
    return 0;
}

int perimeter(int x, int y)
{
    int per;
    per = 2 * (x + y);
    return per;
}
