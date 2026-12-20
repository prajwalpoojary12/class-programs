#include <stdio.h>

union Job {
    float salary;
    int workerNo;
} j;

int main(void)
{
    j.salary = 12.3;
    j.workerNo = 100;
    printf("Salary = %f\n", j.salary);
    printf("Number of workers = %d\n", j.workerNo);
    return 0;
}
