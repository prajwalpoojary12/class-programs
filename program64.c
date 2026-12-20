#include <stdio.h>

int main(void)
{
    FILE *file = fopen("myfile.txt", "r");
    char buffer[100];
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }
    while (fgets(buffer, sizeof(buffer), file) != NULL)
        printf("%s", buffer);
    fclose(file);
    return 0;
}
