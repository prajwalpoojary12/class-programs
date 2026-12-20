#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TITLE_LEN 50
#define AUTHOR_LEN 30
#define NAME_LEN 30
#define LINE_LEN 200
#define LOAN_DAYS 14
#define FINE_PER_DAY 2
#define MAX_BORROW 3
#define DATA_FILE "library_data.txt"

/* Data structures */

struct Book {
    int id;
    char title[TITLE_LEN];
    char author[AUTHOR_LEN];
    int copies;
    int available;
    int timesIssued;
    struct Book *next;
};

struct Member {
    int id;
    char name[NAME_LEN];
    int borrowed;
    int totalFine;
    struct Member *next;
};

struct Transaction {
    int bookId;
    int memberId;
    int issueDay;
    int dueDay;
    int returnDay;
    int fine;
    struct Transaction *next;
};

struct Library {
    struct Book *books;
    struct Member *members;
    struct Transaction *transactions;
    int today;
    int nextBookId;
    int nextMemberId;
    int finesCollected;
};

/* Function prototypes */

void initLibrary(struct Library *lib);
void freeLibrary(struct Library *lib);

void printLine(char ch, int n);
void printHeading(const char *text);
void readLine(const char *prompt, char *buffer, int size);
int readInt(const char *prompt, int min, int max);
int confirm(const char *prompt);
void pauseScreen(void);
void toLowerStr(char *dest, const char *src);
int containsIgnoreCase(const char *text, const char *key);
void trimNewline(char *s);

struct Book *createBook(int id, const char *title, const char *author, int copies);
struct Book *findBook(struct Library *lib, int id);
void addBook(struct Library *lib);
void addBookData(struct Library *lib, const char *title, const char *author, int copies);
void removeBook(struct Library *lib);
void listBooks(struct Library *lib);
void printBookRow(const struct Book *b);
void printBookHeader(void);
void searchBooks(struct Library *lib);
void sortBooksByTitle(struct Library *lib);
void sortBooksByPopularity(struct Library *lib);
void swapBookData(struct Book *a, struct Book *b);
int countBooks(struct Library *lib);

struct Member *createMember(int id, const char *name);
struct Member *findMember(struct Library *lib, int id);
void addMember(struct Library *lib);
void addMemberData(struct Library *lib, const char *name);
void removeMember(struct Library *lib);
void listMembers(struct Library *lib);
void printMemberHeader(void);
void printMemberRow(const struct Member *m);
void payFine(struct Library *lib);
int countMembers(struct Library *lib);

struct Transaction *createTransaction(int bookId, int memberId, int issueDay, int dueDay);
struct Transaction *findOpenTransaction(struct Library *lib, int bookId, int memberId);
void issueBook(struct Library *lib);
void returnBook(struct Library *lib);
void listIssuedBooks(struct Library *lib);
void listOverdueBooks(struct Library *lib);
void advanceDays(struct Library *lib);
int calculateFine(int dueDay, int returnDay);
int countOpenTransactions(struct Library *lib);

void showStatistics(struct Library *lib);
void showPopularBooks(struct Library *lib);

int saveLibrary(struct Library *lib, const char *filename);
int loadLibrary(struct Library *lib, const char *filename);
void loadSampleData(struct Library *lib);

void bookMenu(struct Library *lib);
void memberMenu(struct Library *lib);
void transactionMenu(struct Library *lib);
void reportMenu(struct Library *lib);
void mainMenu(struct Library *lib);

/* Library setup and cleanup */

void initLibrary(struct Library *lib)
{
    lib->books = NULL;
    lib->members = NULL;
    lib->transactions = NULL;
    lib->today = 1;
    lib->nextBookId = 101;
    lib->nextMemberId = 1001;
    lib->finesCollected = 0;
}

void freeLibrary(struct Library *lib)
{
    struct Book *b = lib->books;
    struct Member *m = lib->members;
    struct Transaction *t = lib->transactions;
    void *temp;

    while (b != NULL) {
        temp = b;
        b = b->next;
        free(temp);
    }
    while (m != NULL) {
        temp = m;
        m = m->next;
        free(temp);
    }
    while (t != NULL) {
        temp = t;
        t = t->next;
        free(temp);
    }
    lib->books = NULL;
    lib->members = NULL;
    lib->transactions = NULL;
}

/* Input and output helpers */

void printLine(char ch, int n)
{
    int i;
    for (i = 0; i < n; i++)
        putchar(ch);
    putchar('\n');
}

void printHeading(const char *text)
{
    printf("\n");
    printLine('=', 60);
    printf("  %s\n", text);
    printLine('=', 60);
}

void trimNewline(char *s)
{
    size_t len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) {
        s[len - 1] = '\0';
        len--;
    }
}

void readLine(const char *prompt, char *buffer, int size)
{
    printf("%s", prompt);
    if (fgets(buffer, size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }
    trimNewline(buffer);
}

int readInt(const char *prompt, int min, int max)
{
    char line[LINE_LEN];
    int value;
    char extra;

    while (1) {
        printf("%s", prompt);
        if (fgets(line, sizeof(line), stdin) == NULL)
            return min;
        if (sscanf(line, "%d %c", &value, &extra) == 1) {
            if (value >= min && value <= max)
                return value;
            printf("Please enter a number from %d to %d.\n", min, max);
        } else {
            printf("That is not a valid number.\n");
        }
    }
}

int confirm(const char *prompt)
{
    char line[LINE_LEN];
    printf("%s (y/n): ", prompt);
    if (fgets(line, sizeof(line), stdin) == NULL)
        return 0;
    return tolower((unsigned char)line[0]) == 'y';
}

void pauseScreen(void)
{
    char line[LINE_LEN];
    printf("\nPress Enter to continue...");
    if (fgets(line, sizeof(line), stdin) == NULL)
        return;
}

void toLowerStr(char *dest, const char *src)
{
    int i;
    for (i = 0; src[i] != '\0'; i++)
        dest[i] = (char)tolower((unsigned char)src[i]);
    dest[i] = '\0';
}

int containsIgnoreCase(const char *text, const char *key)
{
    char lowerText[LINE_LEN];
    char lowerKey[LINE_LEN];

    toLowerStr(lowerText, text);
    toLowerStr(lowerKey, key);
    return strstr(lowerText, lowerKey) != NULL;
}

/* Book management */

struct Book *createBook(int id, const char *title, const char *author, int copies)
{
    struct Book *b = (struct Book *)malloc(sizeof(struct Book));
    if (b == NULL) {
        printf("Out of memory.\n");
        return NULL;
    }
    b->id = id;
    strncpy(b->title, title, TITLE_LEN - 1);
    b->title[TITLE_LEN - 1] = '\0';
    strncpy(b->author, author, AUTHOR_LEN - 1);
    b->author[AUTHOR_LEN - 1] = '\0';
    b->copies = copies;
    b->available = copies;
    b->timesIssued = 0;
    b->next = NULL;
    return b;
}

struct Book *findBook(struct Library *lib, int id)
{
    struct Book *b;
    for (b = lib->books; b != NULL; b = b->next) {
        if (b->id == id)
            return b;
    }
    return NULL;
}

int countBooks(struct Library *lib)
{
    int count = 0;
    struct Book *b;
    for (b = lib->books; b != NULL; b = b->next)
        count++;
    return count;
}

void addBookData(struct Library *lib, const char *title, const char *author, int copies)
{
    struct Book *b = createBook(lib->nextBookId, title, author, copies);
    struct Book *last;

    if (b == NULL)
        return;
    lib->nextBookId++;

    if (lib->books == NULL) {
        lib->books = b;
        return;
    }
    last = lib->books;
    while (last->next != NULL)
        last = last->next;
    last->next = b;
}

void addBook(struct Library *lib)
{
    char title[TITLE_LEN];
    char author[AUTHOR_LEN];
    int copies;

    printHeading("ADD A BOOK");
    readLine("Title  : ", title, sizeof(title));
    if (strlen(title) == 0) {
        printf("Title cannot be empty.\n");
        return;
    }
    readLine("Author : ", author, sizeof(author));
    if (strlen(author) == 0)
        strcpy(author, "Unknown");
    copies = readInt("Copies (1-50): ", 1, 50);

    addBookData(lib, title, author, copies);
    printf("Book added with ID %d.\n", lib->nextBookId - 1);
}

void removeBook(struct Library *lib)
{
    int id;
    struct Book **link;
    struct Book *target;

    printHeading("REMOVE A BOOK");
    id = readInt("Enter book ID: ", 1, 999999);

    target = findBook(lib, id);
    if (target == NULL) {
        printf("No book with ID %d.\n", id);
        return;
    }
    if (target->available != target->copies) {
        printf("Cannot remove: some copies are currently issued.\n");
        return;
    }
    if (!confirm("Remove this book permanently"))
        return;

    for (link = &lib->books; *link != NULL; link = &(*link)->next) {
        if (*link == target) {
            *link = target->next;
            free(target);
            printf("Book removed.\n");
            return;
        }
    }
}

void printBookHeader(void)
{
    printf("%-6s %-28s %-18s %6s %6s\n", "ID", "Title", "Author", "Total", "Avail");
    printLine('-', 70);
}

void printBookRow(const struct Book *b)
{
    printf("%-6d %-28.28s %-18.18s %6d %6d\n",
           b->id, b->title, b->author, b->copies, b->available);
}

void listBooks(struct Library *lib)
{
    struct Book *b;

    printHeading("ALL BOOKS");
    if (lib->books == NULL) {
        printf("The library has no books yet.\n");
        return;
    }
    printBookHeader();
    for (b = lib->books; b != NULL; b = b->next)
        printBookRow(b);
    printf("\nTotal titles: %d\n", countBooks(lib));
}

void searchBooks(struct Library *lib)
{
    char key[LINE_LEN];
    struct Book *b;
    int found = 0;

    printHeading("SEARCH BOOKS");
    readLine("Enter part of title or author: ", key, sizeof(key));
    if (strlen(key) == 0) {
        printf("Nothing to search for.\n");
        return;
    }
    for (b = lib->books; b != NULL; b = b->next) {
        if (containsIgnoreCase(b->title, key) || containsIgnoreCase(b->author, key)) {
            if (!found)
                printBookHeader();
            printBookRow(b);
            found++;
        }
    }
    if (!found)
        printf("No matching books.\n");
    else
        printf("\n%d book(s) found.\n", found);
}

void swapBookData(struct Book *a, struct Book *b)
{
    struct Book temp = *a;
    struct Book *nextA = a->next;
    struct Book *nextB = b->next;

    *a = *b;
    *b = temp;
    a->next = nextA;
    b->next = nextB;
}

void sortBooksByTitle(struct Library *lib)
{
    int swapped;
    struct Book *p;
    char t1[TITLE_LEN], t2[TITLE_LEN];

    if (lib->books == NULL || lib->books->next == NULL)
        return;
    do {
        swapped = 0;
        for (p = lib->books; p->next != NULL; p = p->next) {
            toLowerStr(t1, p->title);
            toLowerStr(t2, p->next->title);
            if (strcmp(t1, t2) > 0) {
                swapBookData(p, p->next);
                swapped = 1;
            }
        }
    } while (swapped);
    printf("Books sorted by title.\n");
}

void sortBooksByPopularity(struct Library *lib)
{
    int swapped;
    struct Book *p;

    if (lib->books == NULL || lib->books->next == NULL)
        return;
    do {
        swapped = 0;
        for (p = lib->books; p->next != NULL; p = p->next) {
            if (p->timesIssued < p->next->timesIssued) {
                swapBookData(p, p->next);
                swapped = 1;
            }
        }
    } while (swapped);
}

/* Member management */

struct Member *createMember(int id, const char *name)
{
    struct Member *m = (struct Member *)malloc(sizeof(struct Member));
    if (m == NULL) {
        printf("Out of memory.\n");
        return NULL;
    }
    m->id = id;
    strncpy(m->name, name, NAME_LEN - 1);
    m->name[NAME_LEN - 1] = '\0';
    m->borrowed = 0;
    m->totalFine = 0;
    m->next = NULL;
    return m;
}

struct Member *findMember(struct Library *lib, int id)
{
    struct Member *m;
    for (m = lib->members; m != NULL; m = m->next) {
        if (m->id == id)
            return m;
    }
    return NULL;
}

int countMembers(struct Library *lib)
{
    int count = 0;
    struct Member *m;
    for (m = lib->members; m != NULL; m = m->next)
        count++;
    return count;
}

void addMemberData(struct Library *lib, const char *name)
{
    struct Member *m = createMember(lib->nextMemberId, name);
    struct Member *last;

    if (m == NULL)
        return;
    lib->nextMemberId++;

    if (lib->members == NULL) {
        lib->members = m;
        return;
    }
    last = lib->members;
    while (last->next != NULL)
        last = last->next;
    last->next = m;
}

void addMember(struct Library *lib)
{
    char name[NAME_LEN];

    printHeading("REGISTER A MEMBER");
    readLine("Member name: ", name, sizeof(name));
    if (strlen(name) == 0) {
        printf("Name cannot be empty.\n");
        return;
    }
    addMemberData(lib, name);
    printf("Member registered with ID %d.\n", lib->nextMemberId - 1);
}

void removeMember(struct Library *lib)
{
    int id;
    struct Member **link;
    struct Member *target;

    printHeading("REMOVE A MEMBER");
    id = readInt("Enter member ID: ", 1, 999999);
    target = findMember(lib, id);
    if (target == NULL) {
        printf("No member with ID %d.\n", id);
        return;
    }
    if (target->borrowed > 0) {
        printf("Cannot remove: member still has %d book(s).\n", target->borrowed);
        return;
    }
    if (target->totalFine > 0) {
        printf("Cannot remove: unpaid fine of Rs. %d.\n", target->totalFine);
        return;
    }
    if (!confirm("Remove this member"))
        return;

    for (link = &lib->members; *link != NULL; link = &(*link)->next) {
        if (*link == target) {
            *link = target->next;
            free(target);
            printf("Member removed.\n");
            return;
        }
    }
}

void printMemberHeader(void)
{
    printf("%-6s %-24s %9s %10s\n", "ID", "Name", "Borrowed", "Fine (Rs)");
    printLine('-', 53);
}

void printMemberRow(const struct Member *m)
{
    printf("%-6d %-24.24s %9d %10d\n", m->id, m->name, m->borrowed, m->totalFine);
}

void listMembers(struct Library *lib)
{
    struct Member *m;

    printHeading("ALL MEMBERS");
    if (lib->members == NULL) {
        printf("No members registered yet.\n");
        return;
    }
    printMemberHeader();
    for (m = lib->members; m != NULL; m = m->next)
        printMemberRow(m);
    printf("\nTotal members: %d\n", countMembers(lib));
}

void payFine(struct Library *lib)
{
    int id, amount;
    struct Member *m;

    printHeading("PAY FINE");
    id = readInt("Enter member ID: ", 1, 999999);
    m = findMember(lib, id);
    if (m == NULL) {
        printf("No member with ID %d.\n", id);
        return;
    }
    if (m->totalFine == 0) {
        printf("%s has no pending fine.\n", m->name);
        return;
    }
    printf("%s owes Rs. %d.\n", m->name, m->totalFine);
    amount = readInt("Amount being paid: ", 1, m->totalFine);
    m->totalFine -= amount;
    lib->finesCollected += amount;
    printf("Payment received. Remaining fine: Rs. %d.\n", m->totalFine);
}

/* Issue and return */

struct Transaction *createTransaction(int bookId, int memberId, int issueDay, int dueDay)
{
    struct Transaction *t = (struct Transaction *)malloc(sizeof(struct Transaction));
    if (t == NULL) {
        printf("Out of memory.\n");
        return NULL;
    }
    t->bookId = bookId;
    t->memberId = memberId;
    t->issueDay = issueDay;
    t->dueDay = dueDay;
    t->returnDay = 0;
    t->fine = 0;
    t->next = NULL;
    return t;
}

struct Transaction *findOpenTransaction(struct Library *lib, int bookId, int memberId)
{
    struct Transaction *t;
    for (t = lib->transactions; t != NULL; t = t->next) {
        if (t->bookId == bookId && t->memberId == memberId && t->returnDay == 0)
            return t;
    }
    return NULL;
}

int countOpenTransactions(struct Library *lib)
{
    int count = 0;
    struct Transaction *t;
    for (t = lib->transactions; t != NULL; t = t->next) {
        if (t->returnDay == 0)
            count++;
    }
    return count;
}

int calculateFine(int dueDay, int returnDay)
{
    if (returnDay <= dueDay)
        return 0;
    return (returnDay - dueDay) * FINE_PER_DAY;
}

void issueBook(struct Library *lib)
{
    int bookId, memberId;
    struct Book *b;
    struct Member *m;
    struct Transaction *t;

    printHeading("ISSUE A BOOK");
    memberId = readInt("Member ID: ", 1, 999999);
    m = findMember(lib, memberId);
    if (m == NULL) {
        printf("No member with ID %d.\n", memberId);
        return;
    }
    if (m->totalFine > 0) {
        printf("%s has an unpaid fine of Rs. %d. Pay it first.\n", m->name, m->totalFine);
        return;
    }
    if (m->borrowed >= MAX_BORROW) {
        printf("%s already has %d books, the maximum allowed.\n", m->name, MAX_BORROW);
        return;
    }

    bookId = readInt("Book ID  : ", 1, 999999);
    b = findBook(lib, bookId);
    if (b == NULL) {
        printf("No book with ID %d.\n", bookId);
        return;
    }
    if (b->available == 0) {
        printf("Sorry, all copies of \"%s\" are issued.\n", b->title);
        return;
    }
    if (findOpenTransaction(lib, bookId, memberId) != NULL) {
        printf("%s already has a copy of this book.\n", m->name);
        return;
    }

    t = createTransaction(bookId, memberId, lib->today, lib->today + LOAN_DAYS);
    if (t == NULL)
        return;
    t->next = lib->transactions;
    lib->transactions = t;

    b->available--;
    b->timesIssued++;
    m->borrowed++;
    printf("\"%s\" issued to %s.\n", b->title, m->name);
    printf("Issue day: %d, due day: %d.\n", t->issueDay, t->dueDay);
}

void returnBook(struct Library *lib)
{
    int bookId, memberId;
    struct Book *b;
    struct Member *m;
    struct Transaction *t;

    printHeading("RETURN A BOOK");
    memberId = readInt("Member ID: ", 1, 999999);
    m = findMember(lib, memberId);
    if (m == NULL) {
        printf("No member with ID %d.\n", memberId);
        return;
    }
    bookId = readInt("Book ID  : ", 1, 999999);
    b = findBook(lib, bookId);
    if (b == NULL) {
        printf("No book with ID %d.\n", bookId);
        return;
    }
    t = findOpenTransaction(lib, bookId, memberId);
    if (t == NULL) {
        printf("%s has not borrowed this book.\n", m->name);
        return;
    }

    t->returnDay = lib->today;
    t->fine = calculateFine(t->dueDay, t->returnDay);
    b->available++;
    m->borrowed--;
    m->totalFine += t->fine;

    printf("\"%s\" returned by %s on day %d.\n", b->title, m->name, lib->today);
    if (t->fine > 0)
        printf("Returned %d day(s) late. Fine: Rs. %d.\n", t->returnDay - t->dueDay, t->fine);
    else
        printf("Returned on time. No fine.\n");
}

void listIssuedBooks(struct Library *lib)
{
    struct Transaction *t;
    struct Book *b;
    struct Member *m;
    int found = 0;

    printHeading("CURRENTLY ISSUED BOOKS");
    for (t = lib->transactions; t != NULL; t = t->next) {
        if (t->returnDay != 0)
            continue;
        b = findBook(lib, t->bookId);
        m = findMember(lib, t->memberId);
        if (!found) {
            printf("%-6s %-24s %-14s %5s %5s\n", "BookID", "Title", "Member", "Issue", "Due");
            printLine('-', 60);
        }
        printf("%-6d %-24.24s %-14.14s %5d %5d\n",
               t->bookId,
               b != NULL ? b->title : "(deleted)",
               m != NULL ? m->name : "(deleted)",
               t->issueDay, t->dueDay);
        found++;
    }
    if (!found)
        printf("No books are currently issued.\n");
    else
        printf("\n%d book(s) out on loan. Today is day %d.\n", found, lib->today);
}

void listOverdueBooks(struct Library *lib)
{
    struct Transaction *t;
    struct Book *b;
    struct Member *m;
    int found = 0, days;

    printHeading("OVERDUE BOOKS");
    for (t = lib->transactions; t != NULL; t = t->next) {
        if (t->returnDay != 0 || t->dueDay >= lib->today)
            continue;
        b = findBook(lib, t->bookId);
        m = findMember(lib, t->memberId);
        days = lib->today - t->dueDay;
        if (!found) {
            printf("%-24s %-14s %9s %9s\n", "Title", "Member", "Days late", "Fine (Rs)");
            printLine('-', 60);
        }
        printf("%-24.24s %-14.14s %9d %9d\n",
               b != NULL ? b->title : "(deleted)",
               m != NULL ? m->name : "(deleted)",
               days, days * FINE_PER_DAY);
        found++;
    }
    if (!found)
        printf("No overdue books. Well done!\n");
}

void advanceDays(struct Library *lib)
{
    int days;

    printHeading("ADVANCE THE CALENDAR");
    printf("Today is day %d.\n", lib->today);
    days = readInt("Move forward by how many days (1-365): ", 1, 365);
    lib->today += days;
    printf("Today is now day %d.\n", lib->today);
}

/* Reports */

void showStatistics(struct Library *lib)
{
    struct Book *b;
    int totalCopies = 0, availableCopies = 0, pendingFines = 0;
    struct Member *m;

    printHeading("LIBRARY STATISTICS");
    for (b = lib->books; b != NULL; b = b->next) {
        totalCopies += b->copies;
        availableCopies += b->available;
    }
    for (m = lib->members; m != NULL; m = m->next)
        pendingFines += m->totalFine;

    printf("Today (day number)     : %d\n", lib->today);
    printf("Book titles            : %d\n", countBooks(lib));
    printf("Total copies           : %d\n", totalCopies);
    printf("Copies on the shelf    : %d\n", availableCopies);
    printf("Copies on loan         : %d\n", totalCopies - availableCopies);
    printf("Registered members     : %d\n", countMembers(lib));
    printf("Open loans             : %d\n", countOpenTransactions(lib));
    printf("Fines collected (Rs.)  : %d\n", lib->finesCollected);
    printf("Fines pending (Rs.)    : %d\n", pendingFines);
}

void showPopularBooks(struct Library *lib)
{
    struct Book *b;
    int rank = 0;

    printHeading("MOST POPULAR BOOKS");
    if (lib->books == NULL) {
        printf("No books in the library.\n");
        return;
    }
    sortBooksByPopularity(lib);
    printf("%-5s %-30s %12s\n", "Rank", "Title", "Times issued");
    printLine('-', 50);
    for (b = lib->books; b != NULL && rank < 5; b = b->next) {
        rank++;
        printf("%-5d %-30.30s %12d\n", rank, b->title, b->timesIssued);
    }
}

/* Saving and loading */

int saveLibrary(struct Library *lib, const char *filename)
{
    FILE *fp = fopen(filename, "w");
    struct Book *b;
    struct Member *m;
    struct Transaction *t;

    if (fp == NULL) {
        printf("Could not open %s for writing.\n", filename);
        return 0;
    }
    fprintf(fp, "L|%d|%d|%d|%d\n", lib->today, lib->nextBookId,
            lib->nextMemberId, lib->finesCollected);
    for (b = lib->books; b != NULL; b = b->next)
        fprintf(fp, "B|%d|%s|%s|%d|%d|%d\n", b->id, b->title, b->author,
                b->copies, b->available, b->timesIssued);
    for (m = lib->members; m != NULL; m = m->next)
        fprintf(fp, "M|%d|%s|%d|%d\n", m->id, m->name, m->borrowed, m->totalFine);
    for (t = lib->transactions; t != NULL; t = t->next)
        fprintf(fp, "T|%d|%d|%d|%d|%d|%d\n", t->bookId, t->memberId,
                t->issueDay, t->dueDay, t->returnDay, t->fine);
    fclose(fp);
    return 1;
}

int loadLibrary(struct Library *lib, const char *filename)
{
    FILE *fp = fopen(filename, "r");
    char line[LINE_LEN];
    char title[TITLE_LEN], author[AUTHOR_LEN], name[NAME_LEN];
    int a, b, c, d, e, f;
    struct Book *book, *lastBook = NULL;
    struct Member *member, *lastMember = NULL;
    struct Transaction *trans, *lastTrans = NULL;

    if (fp == NULL)
        return 0;

    freeLibrary(lib);
    initLibrary(lib);

    while (fgets(line, sizeof(line), fp) != NULL) {
        trimNewline(line);
        if (line[0] == 'L') {
            sscanf(line, "L|%d|%d|%d|%d", &lib->today, &lib->nextBookId,
                   &lib->nextMemberId, &lib->finesCollected);
        } else if (line[0] == 'B') {
            if (sscanf(line, "B|%d|%49[^|]|%29[^|]|%d|%d|%d", &a, title, author, &b, &c, &d) == 6) {
                book = createBook(a, title, author, b);
                if (book == NULL)
                    break;
                book->available = c;
                book->timesIssued = d;
                if (lastBook == NULL)
                    lib->books = book;
                else
                    lastBook->next = book;
                lastBook = book;
            }
        } else if (line[0] == 'M') {
            if (sscanf(line, "M|%d|%29[^|]|%d|%d", &a, name, &b, &c) == 4) {
                member = createMember(a, name);
                if (member == NULL)
                    break;
                member->borrowed = b;
                member->totalFine = c;
                if (lastMember == NULL)
                    lib->members = member;
                else
                    lastMember->next = member;
                lastMember = member;
            }
        } else if (line[0] == 'T') {
            if (sscanf(line, "T|%d|%d|%d|%d|%d|%d", &a, &b, &c, &d, &e, &f) == 6) {
                trans = createTransaction(a, b, c, d);
                if (trans == NULL)
                    break;
                trans->returnDay = e;
                trans->fine = f;
                if (lastTrans == NULL)
                    lib->transactions = trans;
                else
                    lastTrans->next = trans;
                lastTrans = trans;
            }
        }
    }
    fclose(fp);
    return 1;
}

void loadSampleData(struct Library *lib)
{
    addBookData(lib, "The C Programming Language", "Kernighan and Ritchie", 3);
    addBookData(lib, "Let Us C", "Yashavant Kanetkar", 5);
    addBookData(lib, "Programming in ANSI C", "E. Balagurusamy", 4);
    addBookData(lib, "Data Structures Using C", "Reema Thareja", 2);
    addBookData(lib, "Introduction to Algorithms", "Cormen", 2);
    addBookData(lib, "Clean Code", "Robert C. Martin", 1);
    addMemberData(lib, "Ananya");
    addMemberData(lib, "Rahul");
    addMemberData(lib, "Prajwal");
    addMemberData(lib, "Divya");
}

/* Menus */

void bookMenu(struct Library *lib)
{
    int choice;

    do {
        printHeading("BOOK MENU");
        printf("1. Add a book\n");
        printf("2. Remove a book\n");
        printf("3. List all books\n");
        printf("4. Search books\n");
        printf("5. Sort books by title\n");
        printf("0. Back\n");
        choice = readInt("Choice: ", 0, 5);
        switch (choice) {
        case 1: addBook(lib); break;
        case 2: removeBook(lib); break;
        case 3: listBooks(lib); break;
        case 4: searchBooks(lib); break;
        case 5: sortBooksByTitle(lib); listBooks(lib); break;
        default: break;
        }
        if (choice != 0)
            pauseScreen();
    } while (choice != 0);
}

void memberMenu(struct Library *lib)
{
    int choice;

    do {
        printHeading("MEMBER MENU");
        printf("1. Register a member\n");
        printf("2. Remove a member\n");
        printf("3. List all members\n");
        printf("4. Pay a fine\n");
        printf("0. Back\n");
        choice = readInt("Choice: ", 0, 4);
        switch (choice) {
        case 1: addMember(lib); break;
        case 2: removeMember(lib); break;
        case 3: listMembers(lib); break;
        case 4: payFine(lib); break;
        default: break;
        }
        if (choice != 0)
            pauseScreen();
    } while (choice != 0);
}

void transactionMenu(struct Library *lib)
{
    int choice;

    do {
        printHeading("ISSUE AND RETURN MENU");
        printf("1. Issue a book\n");
        printf("2. Return a book\n");
        printf("3. Books currently issued\n");
        printf("4. Overdue books\n");
        printf("5. Advance the calendar\n");
        printf("0. Back\n");
        choice = readInt("Choice: ", 0, 5);
        switch (choice) {
        case 1: issueBook(lib); break;
        case 2: returnBook(lib); break;
        case 3: listIssuedBooks(lib); break;
        case 4: listOverdueBooks(lib); break;
        case 5: advanceDays(lib); break;
        default: break;
        }
        if (choice != 0)
            pauseScreen();
    } while (choice != 0);
}

void reportMenu(struct Library *lib)
{
    int choice;

    do {
        printHeading("REPORTS MENU");
        printf("1. Library statistics\n");
        printf("2. Most popular books\n");
        printf("0. Back\n");
        choice = readInt("Choice: ", 0, 2);
        switch (choice) {
        case 1: showStatistics(lib); break;
        case 2: showPopularBooks(lib); break;
        default: break;
        }
        if (choice != 0)
            pauseScreen();
    } while (choice != 0);
}

void mainMenu(struct Library *lib)
{
    int choice;

    do {
        printHeading("LIBRARY MANAGEMENT SYSTEM");
        printf("Day %d\n\n", lib->today);
        printf("1. Books\n2. Members\n3. Issue and return\n4. Reports\n");
        printf("5. Save data\n6. Load saved data\n0. Exit\n");
        choice = readInt("Choice: ", 0, 6);
        switch (choice) {
        case 1: bookMenu(lib); break;
        case 2: memberMenu(lib); break;
        case 3: transactionMenu(lib); break;
        case 4: reportMenu(lib); break;
        case 5:
            if (saveLibrary(lib, DATA_FILE))
                printf("Data saved to %s.\n", DATA_FILE);
            break;
        case 6:
            if (loadLibrary(lib, DATA_FILE))
                printf("Data loaded from %s.\n", DATA_FILE);
            else
                printf("No saved data found.\n");
            break;
        case 0:
            if (confirm("Save before exiting"))
                saveLibrary(lib, DATA_FILE);
            break;
        default: break;
        }
    } while (choice != 0);
}

int main(void)
{
    struct Library lib;

    initLibrary(&lib);
    if (!loadLibrary(&lib, DATA_FILE))
        loadSampleData(&lib);

    mainMenu(&lib);

    freeLibrary(&lib);
    printf("Goodbye!\n");
    return 0;
}
