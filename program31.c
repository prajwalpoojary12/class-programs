#include <stdio.h>
#include <string.h>

int main(void)
{
    char a[100], b[50];
    printf("Enter two strings: ");
    scanf("%49s%49s", a, b);
    int choice;
    printf("1.Length 2.Compare 3.Copy 4.Join: ");
    scanf("%d", &choice);
    switch (choice) {
    case 1: printf("%d and %d\n", (int)strlen(a), (int)strlen(b)); break;
    case 2: printf(strcmp(a, b) == 0 ? "Same\n" : "Different\n"); break;
    case 3: strcpy(b, a); printf("Copy = %s\n", b); break;
    case 4: strcat(a, b); printf("Joined = %s\n", a); break;
    default: printf("Invalid choice\n");
    }
    return 0;
}
