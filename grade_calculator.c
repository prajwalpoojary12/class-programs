/*
 * First Year BE - Computational Thinking and Programming
 * Topic: 03 Decision Making
 * Program: Grade Calculator
 * Exercise ID: 031
 *
 * Learning objective:
 * Practise 03 decision making using the C programming language.
 * Compile: gcc grade_calculator.c -o grade_calculator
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
    printf("  CTP PRACTICE: Grade Calculator\n");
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
