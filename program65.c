#include <stdio.h>

int main(void)
{
    FILE *file = fopen("myfile1.txt", "w");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }
    fprintf(file, "Hello, File!\n");
    fputs("Another line.\n", file);
    fclose(file);
    printf("Data written to myfile1.txt\n");
    return 0;
}
