#include <stdio.h>

int main(void)
{
    FILE *file = fopen("myfile.txt", "a");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }
    fprintf(file, "Appended line.\n");
    fclose(file);
    printf("Line appended to myfile.txt\n");
    return 0;
}
