#include <stdio.h>

int main(void)
{
    FILE *file;
    int ch;

    file = fopen("myfile.txt", "w");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }
    fputs("Detecting end of file.\n", file);
    fclose(file);

    file = fopen("myfile.txt", "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }
    while ((ch = fgetc(file)) != EOF)
        putchar(ch);
    if (feof(file))
        printf("End of file reached.\n");
    fclose(file);
    return 0;
}
