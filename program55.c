#include <stdio.h>
#include <string.h>

struct employee {
    int emp_no;
    char empname[20];
    int age;
    float emp_sal;
};

int main(void)
{
    struct employee emp1;
    emp1.emp_no = 65421;
    strcpy(emp1.empname, "Hari");
    emp1.age = 29;
    emp1.emp_sal = 25000.00;
    printf("Employee Number=%d\n", emp1.emp_no);
    printf("Employee Name=%s\n", emp1.empname);
    printf("Employee Age=%d\n", emp1.age);
    printf("Employee Salary=%f\n", emp1.emp_sal);
    return 0;
}
