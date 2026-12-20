#include <stdio.h>

struct employee {
    int emp_no;
    char empname[20];
    int age;
    float emp_sal;
};

int main(void)
{
    struct employee emp1[20];
    int n, i;
    printf("Enter the number of employee entries\n");
    scanf("%d", &n);
    for (i = 0; i < n; i++) {
        printf("Enter the details of employee %d\n", i + 1);
        printf("Enter Employee Number:");
        scanf("%d", &emp1[i].emp_no);
        printf("Enter Employee Name:");
        scanf("%19s", emp1[i].empname);
        printf("Enter Employee age:");
        scanf("%d", &emp1[i].age);
        printf("Enter Employee salary:");
        scanf("%f", &emp1[i].emp_sal);
    }
    printf("\nEMP_NO\t EMP_NAME\t EMP_AGE\t EMP_SALARY\n");
    for (i = 0; i < n; i++)
        printf("%d\t%s\t%d\t%f\n", emp1[i].emp_no, emp1[i].empname,
               emp1[i].age, emp1[i].emp_sal);
    return 0;
}
