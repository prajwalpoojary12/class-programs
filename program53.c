#include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 50
#define SUBJECTS 3

struct Student {
    int roll;
    char name[30];
    int marks[SUBJECTS];
    int total;
    float average;
    char grade;
};

void addStudent(struct Student s[], int *count);
void displayAll(struct Student s[], int count);
void searchByRoll(struct Student s[], int count);
void sortByTotal(struct Student s[], int count);
void showTopper(struct Student s[], int count);
void calculateResult(struct Student *p);
char findGrade(float average);
void swapStudents(struct Student *a, struct Student *b);
void printLine(void);
int menu(void);

int main(void)
{
    struct Student students[MAX_STUDENTS];
    int count = 0;
    int choice;

    printf("STUDENT RECORD MANAGEMENT SYSTEM\n");

    do {
        choice = menu();
        switch (choice) {
        case 1:
            addStudent(students, &count);
            break;
        case 2:
            displayAll(students, count);
            break;
        case 3:
            searchByRoll(students, count);
            break;
        case 4:
            sortByTotal(students, count);
            displayAll(students, count);
            break;
        case 5:
            showTopper(students, count);
            break;
        case 0:
            printf("Thank you. Goodbye!\n");
            break;
        default:
            printf("Invalid choice, try again.\n");
        }
    } while (choice != 0);

    return 0;
}

int menu(void)
{
    int choice;
    printLine();
    printf("1. Add student\n");
    printf("2. Display all students\n");
    printf("3. Search by roll number\n");
    printf("4. Sort by total marks (highest first)\n");
    printf("5. Show topper\n");
    printf("0. Exit\n");
    printLine();
    printf("Enter your choice: ");
    if (scanf("%d", &choice) != 1) {
        while (getchar() != '\n')
            ;
        return -1;
    }
    return choice;
}

void printLine(void)
{
    int i;
    for (i = 0; i < 45; i++)
        putchar('-');
    putchar('\n');
}

char findGrade(float average)
{
    if (average >= 90)
        return 'S';
    else if (average >= 75)
        return 'A';
    else if (average >= 60)
        return 'B';
    else if (average >= 40)
        return 'C';
    return 'F';
}

void calculateResult(struct Student *p)
{
    int i;
    p->total = 0;
    for (i = 0; i < SUBJECTS; i++)
        p->total += p->marks[i];
    p->average = (float)p->total / SUBJECTS;
    p->grade = findGrade(p->average);
}

void addStudent(struct Student s[], int *count)
{
    int i, j, roll, duplicate;

    if (*count >= MAX_STUDENTS) {
        printf("Student list is full.\n");
        return;
    }

    printf("Enter roll number: ");
    scanf("%d", &roll);

    duplicate = 0;
    for (i = 0; i < *count; i++) {
        if (s[i].roll == roll) {
            duplicate = 1;
            break;
        }
    }
    if (duplicate) {
        printf("Roll number %d already exists.\n", roll);
        return;
    }

    s[*count].roll = roll;
    printf("Enter name (no spaces): ");
    scanf("%29s", s[*count].name);

    for (j = 0; j < SUBJECTS; j++) {
        do {
            printf("Enter marks for subject %d (0-100): ", j + 1);
            scanf("%d", &s[*count].marks[j]);
            if (s[*count].marks[j] < 0 || s[*count].marks[j] > 100)
                printf("Marks must be between 0 and 100.\n");
        } while (s[*count].marks[j] < 0 || s[*count].marks[j] > 100);
    }

    calculateResult(&s[*count]);
    (*count)++;
    printf("Student added successfully.\n");
}

void displayAll(struct Student s[], int count)
{
    int i;
    if (count == 0) {
        printf("No records to display.\n");
        return;
    }
    printLine();
    printf("%-6s %-12s %4s %4s %4s %6s %6s %5s\n",
           "Roll", "Name", "M1", "M2", "M3", "Total", "Avg", "Grade");
    printLine();
    for (i = 0; i < count; i++) {
        printf("%-6d %-12s %4d %4d %4d %6d %6.2f %5c\n",
               s[i].roll, s[i].name, s[i].marks[0], s[i].marks[1],
               s[i].marks[2], s[i].total, s[i].average, s[i].grade);
    }
    printLine();
}

void searchByRoll(struct Student s[], int count)
{
    int i, roll;
    printf("Enter roll number to search: ");
    scanf("%d", &roll);
    for (i = 0; i < count; i++) {
        if (s[i].roll == roll) {
            printf("Found: %s, total %d, average %.2f, grade %c\n",
                   s[i].name, s[i].total, s[i].average, s[i].grade);
            return;
        }
    }
    printf("No student with roll number %d.\n", roll);
}

void swapStudents(struct Student *a, struct Student *b)
{
    struct Student temp;
    temp = *a;
    *a = *b;
    *b = temp;
}

void sortByTotal(struct Student s[], int count)
{
    int i, j;
    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count - i - 1; j++) {
            if (s[j].total < s[j + 1].total)
                swapStudents(&s[j], &s[j + 1]);
        }
    }
    if (count > 1)
        printf("Records sorted by total marks.\n");
}

void showTopper(struct Student s[], int count)
{
    int i, best = 0;
    if (count == 0) {
        printf("No records available.\n");
        return;
    }
    for (i = 1; i < count; i++) {
        if (s[i].total > s[best].total)
            best = i;
    }
    printf("Topper: %s (roll %d) with %d marks, grade %c\n",
           s[best].name, s[best].roll, s[best].total, s[best].grade);
}
