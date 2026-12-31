/*
 * First Year BE - Computational Thinking and Programming
 * Topic: 07 Functions Recursion
 * Program: Recursive Factorial
 * Exercise ID: 090
 *
 * Learning objective:
 * Practise 07 functions recursion using the C programming language.
 * Compile: gcc recursive_factorial.c -o recursive_factorial
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Function prototypes */
void display_title(void);
int calculate(int a, int b);

void display_title(void)
{
    printf("\n==============================================\n");
    printf("  CTP PRACTICE: Recursive Factorial\n");
    printf("==============================================\n");
}

int calculate(int a, int b)
{
    return a + b;
}

int main(void)
{
    int first, second;

    display_title();
    printf("Enter two integers: ");

    if (scanf("%d %d", &first, &second) != 2)
    {
        printf("Invalid input. Please enter two integers.\n");
        return 1;
    }

    printf("First number  : %d\n", first);
    printf("Second number : %d\n", second);
    printf("Sum           : %d\n", calculate(first, second));

    /*
     * Practice extension:
     * 1. Change the input values and observe the output.
     * 2. Trace the program manually using a dry-run table.
     * 3. Add input validation and test boundary cases.
     * 4. Explain the algorithm in your own words.
     */

    return 0;
}
