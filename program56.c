#include <stdio.h>

struct employee {
    int emp_no;
    char empname[20];
    int age;
    float emp_sal;
};

int main(void)
{
    struct employee emp1;
    printf("Enter Employee Number:");
    scanf("%d", &emp1.emp_no);
    printf("Enter Employee Name:");
    scanf("%19s", emp1.empname);
    printf("Enter Employee age:");
    scanf("%d", &emp1.age);
    printf("Enter Employee salary:");
    scanf("%f", &emp1.emp_sal);
    printf("Employee Number=%d\n", emp1.emp_no);
    printf("Employee Name=%s\n", emp1.empname);
    printf("Employee Age=%d\n", emp1.age);
    printf("Employee Salary=%f\n", emp1.emp_sal);
    return 0;
}
