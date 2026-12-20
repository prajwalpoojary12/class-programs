#include <stdio.h>

struct stud_dob {
    int day;
    int month;
    int year;
};

struct student {
    int rollno;
    char sname[20];
    struct stud_dob date;
};

int main(void)
{
    struct student s;
    printf("Enter Student Rollno :");
    scanf("%d", &s.rollno);
    printf("Enter Student Name :");
    scanf("%19s", s.sname);
    printf("Enter date of birth as day month year:");
    scanf("%d%d%d", &s.date.day, &s.date.month, &s.date.year);
    printf("Student Details are\n");
    printf("Student Rollno = %d\n", s.rollno);
    printf("Student Name = %s\n", s.sname);
    printf("Student DOB = %d-%d-%d\n", s.date.day, s.date.month, s.date.year);
    return 0;
}
