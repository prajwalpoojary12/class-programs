#include <stdio.h>

union values {
    int integer_val;
};

int main(void)
{
    union values arr1[2] = {{10}, {20}};
    printf("arr1[0].integer_val: %d\n", arr1[0].integer_val);
    printf("arr1[1].integer_val: %d\n", arr1[1].integer_val);
    printf("Sizeof(union values): %d\n", (int)sizeof(union values));
    return 0;
}
