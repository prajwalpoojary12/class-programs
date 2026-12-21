#include <stdio.h>

struct Student {
    int roll;
    char name[20];
    float marks;
};

int main(void)
{
    struct Student s, r;
    FILE *fp;

    printf("Enter roll, name and marks: ");
    scanf("%d %19s %f", &s.roll, s.name, &s.marks);

    fp = fopen("student.txt", "w");
    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }
    fprintf(fp, "%d %s %f\n", s.roll, s.name, s.marks);
    fclose(fp);

    fp = fopen("student.txt", "r");
    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }
    fscanf(fp, "%d %19s %f", &r.roll, r.name, &r.marks);
    fclose(fp);

    printf("Read from file: %d %s %.2f\n", r.roll, r.name, r.marks);
    return 0;
}
