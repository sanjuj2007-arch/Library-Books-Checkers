#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <errno.h>

#define MAX_BOOKS 100
#define TITLE_SIZE 100

struct Book
{
    int id;
    char name[TITLE_SIZE];
    int available;
};

struct Book books[MAX_BOOKS] =
{
    {101, "Clean Code", 1},
    {102, "The Hobbit", 1},
    {103, "Wings of Fire", 1},
    {104, "The Alchemist", 1},
    {105, "Data Structures in C", 1},
    {106, "Computer Networks", 1},
    {107, "Database Systems", 1},
    {108, "Operating System Concepts", 1},
    {109, "Java Programming", 1},
    {110, "Python Basics", 1}
};

int bookCount = 10;

/* Read a full line, including spaces in book names. */
int readLine(char text[], int size)
{
    if (fgets(text, size, stdin) == NULL)
        return 0;

    char *newline = strchr(text, '\n');

    if (newline != NULL)
        *newline = '\0';
    else if (!feof(stdin))
    {
        int ch = getchar();

        if (ch != '\n' && ch != EOF)
        {
            while ((ch = getchar()) != '\n' && ch != EOF)
                ;

            printf("Input is too long!\n");
            return -1;
        }
    }

    /* Remove leading and trailing spaces. */
    char *start = text;

    while (isspace((unsigned char)*start))
        start++;

    memmove(text, start, strlen(start) + 1);

    size_t length = strlen(text);

    while (length > 0 && isspace((unsigned char)text[length - 1]))
        text[--length] = '\0';

    return 1;
}

/* Check that the input is a valid positive integer. */
int getNumber(const char text[], int *number)
{
    char *end;
    errno = 0;

    long value = strtol(text, &end, 10);

    if (text == end || *end != '\0' || errno == ERANGE ||
        value < 1 || value > INT_MAX)
        return 0;

    *number = (int)value;
    return 1;
}

/* Compare names without considering uppercase or lowercase. */
int sameName(const char a[], const char b[])
{
    while (*a && *b)
    {
        if (tolower((unsigned char)*a) !=
            tolower((unsigned char)*b))
            return 0;

        a++;
        b++;
    }

    return *a == *b;
}

/* Find a book using its ID. */
int findByID(int id)
{
    for (int i = 0; i < bookCount; i++)
        if (books[i].id == id)
            return i;

    return -1;
}

/* Find a book using its name. */
int findByName(const char name[])
{
    for (int i = 0; i < bookCount; i++)
        if (sameName(books[i].name, name))
            return i;

    return -1;
}

/* Search using either the book ID or the complete book name. */
int selectBook(void)
{
    char query[TITLE_SIZE];
    int id, index = -1;

    printf("Enter book ID or book name: ");

    if (readLine(query, sizeof(query)) != 1)
        return -1;

    if (query[0] == '\0')
    {
        printf("Search cannot be empty!\n");
        return -1;
    }

    if (getNumber(query, &id))
        index = findByID(id);

    if (index == -1)
        index = findByName(query);

    if (index == -1)
        printf("Book not found!\n");

    return index;
}

/* Add a new book record. */
void addBook(void)
{
    int id;
    char input[TITLE_SIZE], name[TITLE_SIZE];

    if (bookCount == MAX_BOOKS)
    {
        printf("Library is full!\n");
        return;
    }

    printf("Enter new book ID: ");

    if (readLine(input, sizeof(input)) != 1)
        return;

    if (!getNumber(input, &id))
    {
        printf("Invalid book ID!\n");
        return;
    }

    if (findByID(id) != -1)
    {
        printf("Book ID already exists!\n");
        return;
    }

    printf("Enter book name: ");

    if (readLine(name, sizeof(name)) != 1)
        return;

    if (name[0] == '\0')
    {
        printf("Book name cannot be empty!\n");
        return;
    }

    if (findByName(name) != -1)
    {
        printf("Book name already exists!\n");
        return;
    }

    books[bookCount].id = id;
    strcpy(books[bookCount].name, name);
    books[bookCount].available = 1;

    bookCount++;

    printf("Book record added successfully!\n");
}

/* Display all records or only available books. */
void displayBooks(int availableOnly)
{
    int displayed = 0;

    printf("\n%s\n",
           availableOnly ? "AVAILABLE BOOKS" : "ALL BOOK RECORDS");

    printf("------------------------------------------------------------\n");
    printf("%-6s %-35s %s\n", "ID", "Book Name", "Status");
    printf("------------------------------------------------------------\n");

    for (int i = 0; i < bookCount; i++)
    {
        if (availableOnly && !books[i].available)
            continue;

        printf("%-6d %-35s %s\n",
               books[i].id,
               books[i].name,
               books[i].available ? "Available" : "Issued");

        displayed++;
    }

    if (displayed == 0)
        printf("No books available.\n");

    printf("------------------------------------------------------------\n");
    printf("Total records displayed: %d\n", displayed);
}

/* Search for a particular book. */
void searchBook(void)
{
    int index = selectBook();

    if (index == -1)
        return;

    printf("\nBook ID: %d\n", books[index].id);
    printf("Book Name: %s\n", books[index].name);

    printf("Status: %s\n",
           books[index].available ? "Available" : "Issued");
}

/* Issue a book. */
void issueBook(void)
{
    int index = selectBook();

    if (index == -1)
        return;

    if (!books[index].available)
    {
        printf("Book is already issued!\n");
        return;
    }

    books[index].available = 0;

    printf("Book issued successfully: %s\n", books[index].name);
}

/* Return an issued book. */
void returnBook(void)
{
    int index = selectBook();

    if (index == -1)
        return;

    if (books[index].available)
    {
        printf("Book has not been issued!\n");
        return;
    }

    books[index].available = 1;

    printf("Book returned successfully: %s\n", books[index].name);
}

/* Main function */
int main(void)
{
    int choice = 0;
    char input[50];

    do
    {
        printf("\n====================================\n");
        printf("       LIBRARY BOOK CHECKER\n");
        printf("====================================\n");
        printf("1. Add Book Record\n");
        printf("2. Display All Records\n");
        printf("3. Display Available Books\n");
        printf("4. Search Book by ID or Name\n");
        printf("5. Issue a Book\n");
        printf("6. Return a Book\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");

        int status = readLine(input, sizeof(input));

        if (status == 0)
            break;

        if (status != 1 || !getNumber(input, &choice))
        {
            printf("Invalid choice!\n");
            choice = 0;
            continue;
        }

        switch (choice)
        {
            case 1:
                addBook();
                break;

            case 2:
                displayBooks(0);
                break;

            case 3:
                displayBooks(1);
                break;

            case 4:
                searchBook();
                break;

            case 5:
                issueBook();
                break;

            case 6:
                returnBook();
                break;

            case 7:
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 7);

    printf("Thank you\n");

    return 0;
}