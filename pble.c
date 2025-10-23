#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_BOOKS 50000
#define MAX_TITLE_LEN 200
#define MAX_AUTHOR_LEN 100
#define MAX_ID_LEN 20
#define MAX_ISBN_LEN 20
#define MAX_CATEGORY_LEN 50
#define HASH_TABLE_SIZE 60013
#define TRIE_CHILDREN 27

/* ==================== DATA STRUCTURES ==================== */

typedef struct Book {
    char id[MAX_ID_LEN];
    char title[MAX_TITLE_LEN];
    char author[MAX_AUTHOR_LEN];
    char isbn[MAX_ISBN_LEN];
    char category[MAX_CATEGORY_LEN];
    int year;
    int available;
    char borrower[MAX_AUTHOR_LEN];
    char dueDate[20];
} Book;

typedef struct BSTNode {
    Book book;
    struct BSTNode *left;
    struct BSTNode *right;
} BSTNode;

typedef struct HashNode {
    Book book;
    struct HashNode *next;
} HashNode;

typedef struct TrieNode {
    struct TrieNode *children[TRIE_CHILDREN];
    int isEndOfWord;
    int bookIndices[100];
    int bookCount;
} TrieNode;

/* Global data structures */
Book books[MAX_BOOKS];
int bookCount = 0;
HashNode *hashTable[HASH_TABLE_SIZE];
BSTNode *bstRoot = NULL;
TrieNode *trieRoot = NULL;

/* ==================== UTILITY FUNCTIONS ==================== */

int charToIndex(char c) {
    c = tolower(c);
    if (c == ' ') return 26;
    if (c >= 'a' && c <= 'z') return c - 'a';
    return -1;
}

unsigned int hashFunction(const char *str) {
    unsigned int hash = 5381;
    int c;
    while ((c = *str++))
        hash = ((hash << 5) + hash) + c;
    return hash % HASH_TABLE_SIZE;
}

void toLowerCase(char *str, char *result) {
    int i = 0;
    while (str[i]) {
        result[i] = tolower(str[i]);
        i++;
    }
    result[i] = '\0';
}

void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void pauseScreen() {
    printf("\n\nPress Enter to continue...");
    while(getchar() != '\n');
    getchar();
}

/* ==================== TRIE OPERATIONS ==================== */

TrieNode* createTrieNode() {
    int i;
    TrieNode *node = (TrieNode*)malloc(sizeof(TrieNode));
    node->isEndOfWord = 0;
    node->bookCount = 0;
    for (i = 0; i < TRIE_CHILDREN; i++)
        node->children[i] = NULL;
    return node;
}

void trieInsert(TrieNode *root, const char *key, int bookIndex) {
    int i, index;
    TrieNode *current = root;
    char lowerKey[MAX_TITLE_LEN];
    toLowerCase((char*)key, lowerKey);
    
    for (i = 0; lowerKey[i] != '\0'; i++) {
        index = charToIndex(lowerKey[i]);
        if (index == -1) continue;
        
        if (current->children[index] == NULL)
            current->children[index] = createTrieNode();
        
        current = current->children[index];
    }
    
    current->isEndOfWord = 1;
    if (current->bookCount < 100) {
        current->bookIndices[current->bookCount++] = bookIndex;
    }
}

void collectBooks(TrieNode *node, int *results, int *resultCount);

void trieSearch(TrieNode *root, const char *prefix, int *results, int *resultCount) {
    int i, index;
    TrieNode *current = root;
    char lowerPrefix[MAX_TITLE_LEN];
    toLowerCase((char*)prefix, lowerPrefix);
    
    for (i = 0; lowerPrefix[i] != '\0'; i++) {
        index = charToIndex(lowerPrefix[i]);
        if (index == -1 || current->children[index] == NULL) {
            *resultCount = 0;
            return;
        }
        current = current->children[index];
    }
    
    collectBooks(current, results, resultCount);
}

void collectBooks(TrieNode *node, int *results, int *resultCount) {
    int i;
    if (node == NULL) return;
    
    if (node->isEndOfWord) {
        for (i = 0; i < node->bookCount && *resultCount < MAX_BOOKS; i++) {
            results[(*resultCount)++] = node->bookIndices[i];
        }
    }
    
    for (i = 0; i < TRIE_CHILDREN; i++) {
        collectBooks(node->children[i], results, resultCount);
    }
}

/* ==================== HASH TABLE OPERATIONS ==================== */

void hashInsert(const char *id, Book book) {
    unsigned int index = hashFunction(id);
    HashNode *newNode = (HashNode*)malloc(sizeof(HashNode));
    newNode->book = book;
    newNode->next = hashTable[index];
    hashTable[index] = newNode;
}

Book* hashSearch(const char *id) {
    unsigned int index;
    HashNode *current;
    
    index = hashFunction(id);
    current = hashTable[index];
    
    while (current != NULL) {
        if (strcmp(current->book.id, id) == 0) {
            return &(current->book);
        }
        current = current->next;
    }
    return NULL;
}

/* ==================== SEARCH FUNCTIONS ==================== */

void searchByTitle(const char *query, int *results, int *resultCount) {
    int i;
    char lowerQuery[MAX_TITLE_LEN];
    char lowerTitle[MAX_TITLE_LEN];
    
    *resultCount = 0;
    toLowerCase((char*)query, lowerQuery);
    
    for (i = 0; i < bookCount; i++) {
        toLowerCase(books[i].title, lowerTitle);
        if (strstr(lowerTitle, lowerQuery) != NULL) {
            results[(*resultCount)++] = i;
        }
    }
}

void searchByAuthor(const char *query, int *results, int *resultCount) {
    int i;
    char lowerQuery[MAX_AUTHOR_LEN];
    char lowerAuthor[MAX_AUTHOR_LEN];
    
    *resultCount = 0;
    toLowerCase((char*)query, lowerQuery);
    
    for (i = 0; i < bookCount; i++) {
        toLowerCase(books[i].author, lowerAuthor);
        if (strstr(lowerAuthor, lowerQuery) != NULL) {
            results[(*resultCount)++] = i;
        }
    }
}

void searchByCategory(const char *category, int *results, int *resultCount) {
    int i;
    char lowerQuery[MAX_CATEGORY_LEN];
    char lowerCategory[MAX_CATEGORY_LEN];
    
    *resultCount = 0;
    toLowerCase((char*)category, lowerQuery);
    
    for (i = 0; i < bookCount; i++) {
        toLowerCase(books[i].category, lowerCategory);
        if (strcmp(lowerCategory, lowerQuery) == 0) {
            results[(*resultCount)++] = i;
        }
    }
}

/* ==================== BOOK MANAGEMENT ==================== */

void addNewBook() {
    Book newBook;
    int i;
    
    clearScreen();
    printf("\n==========================================================\n");
    printf("                    ADD NEW BOOK                          \n");
    printf("==========================================================\n\n");
    
    if (bookCount >= MAX_BOOKS) {
        printf("ERROR: Library is at maximum capacity!\n");
        pauseScreen();
        return;
    }
    
    printf("Enter Book ID (e.g., BOOK00001): ");
    scanf("%s", newBook.id);
    getchar();
    
    /* Check if ID already exists */
    if (hashSearch(newBook.id) != NULL) {
        printf("\nERROR: Book ID already exists!\n");
        pauseScreen();
        return;
    }
    
    printf("Enter Title: ");
    fgets(newBook.title, MAX_TITLE_LEN, stdin);
    newBook.title[strcspn(newBook.title, "\n")] = 0;
    
    printf("Enter Author: ");
    fgets(newBook.author, MAX_AUTHOR_LEN, stdin);
    newBook.author[strcspn(newBook.author, "\n")] = 0;
    
    printf("Enter ISBN: ");
    scanf("%s", newBook.isbn);
    
    printf("Enter Category (Fiction/Non-Fiction/Science/History/etc.): ");
    scanf("%s", newBook.category);
    
    printf("Enter Publication Year: ");
    scanf("%d", &newBook.year);
    
    newBook.available = 1;
    strcpy(newBook.borrower, "N/A");
    strcpy(newBook.dueDate, "N/A");
    
    /* Add to library */
    books[bookCount] = newBook;
    hashInsert(newBook.id, newBook);
    trieInsert(trieRoot, newBook.title, bookCount);
    bookCount++;
    
    printf("\n[SUCCESS] Book added successfully!\n");
    printf("\nBook Details:\n");
    printf("  ID: %s\n", newBook.id);
    printf("  Title: %s\n", newBook.title);
    printf("  Author: %s\n", newBook.author);
    
    pauseScreen();
}

void checkoutBook() {
    char id[MAX_ID_LEN];
    char borrowerName[MAX_AUTHOR_LEN];
    int i;
    Book *book;
    
    clearScreen();
    printf("\n==========================================================\n");
    printf("                   CHECKOUT BOOK                          \n");
    printf("==========================================================\n\n");
    
    printf("Enter Book ID: ");
    scanf("%s", id);
    getchar();
    
    book = hashSearch(id);
    
    if (book == NULL) {
        printf("\nERROR: Book not found!\n");
        pauseScreen();
        return;
    }
    
    if (!book->available) {
        printf("\nSORRY: Book is already checked out!\n");
        printf("Borrowed by: %s\n", book->borrower);
        printf("Due date: %s\n", book->dueDate);
        pauseScreen();
        return;
    }
    
    printf("\nBook Found:\n");
    printf("  Title: %s\n", book->title);
    printf("  Author: %s\n", book->author);
    printf("\nEnter Borrower Name: ");
    fgets(borrowerName, MAX_AUTHOR_LEN, stdin);
    borrowerName[strcspn(borrowerName, "\n")] = 0;
    
    printf("Enter Due Date (DD/MM/YYYY): ");
    fgets(book->dueDate, 20, stdin);
    book->dueDate[strcspn(book->dueDate, "\n")] = 0;
    
    strcpy(book->borrower, borrowerName);
    book->available = 0;
    
    /* Update in main array */
    for (i = 0; i < bookCount; i++) {
        if (strcmp(books[i].id, id) == 0) {
            books[i] = *book;
            break;
        }
    }
    
    printf("\n[SUCCESS] Book checked out successfully!\n");
    printf("Please return by: %s\n", book->dueDate);
    
    pauseScreen();
}

void returnBook() {
    char id[MAX_ID_LEN];
    int i;
    Book *book;
    
    clearScreen();
    printf("\n==========================================================\n");
    printf("                    RETURN BOOK                           \n");
    printf("==========================================================\n\n");
    
    printf("Enter Book ID: ");
    scanf("%s", id);
    getchar();
    
    book = hashSearch(id);
    
    if (book == NULL) {
        printf("\nERROR: Book not found!\n");
        pauseScreen();
        return;
    }
    
    if (book->available) {
        printf("\nNOTE: This book is already in the library!\n");
        pauseScreen();
        return;
    }
    
    printf("\nReturning Book:\n");
    printf("  Title: %s\n", book->title);
    printf("  Borrowed by: %s\n", book->borrower);
    printf("  Due date: %s\n", book->dueDate);
    
    book->available = 1;
    strcpy(book->borrower, "N/A");
    strcpy(book->dueDate, "N/A");
    
    /* Update in main array */
    for (i = 0; i < bookCount; i++) {
        if (strcmp(books[i].id, id) == 0) {
            books[i] = *book;
            break;
        }
    }
    
    printf("\n[SUCCESS] Book returned successfully!\n");
    printf("Thank you!\n");
    
    pauseScreen();
}

void displayBookDetails(Book *book) {
    printf("\n----------------------------------------------------------\n");
    printf("  Book ID     : %s\n", book->id);
    printf("  Title       : %s\n", book->title);
    printf("  Author      : %s\n", book->author);
    printf("  ISBN        : %s\n", book->isbn);
    printf("  Category    : %s\n", book->category);
    printf("  Year        : %d\n", book->year);
    printf("  Status      : %s\n", book->available ? "AVAILABLE" : "CHECKED OUT");
    if (!book->available) {
        printf("  Borrower    : %s\n", book->borrower);
        printf("  Due Date    : %s\n", book->dueDate);
    }
    printf("----------------------------------------------------------\n");
}

void displaySearchResults(int *results, int resultCount) {
    int i;
    
    if (resultCount == 0) {
        printf("\nNo books found matching your search.\n");
        return;
    }
    
    printf("\n========== SEARCH RESULTS (%d book(s) found) ==========\n", resultCount);
    
    for (i = 0; i < resultCount && i < 50; i++) {
        Book *book = &books[results[i]];
        printf("\n%d. [%s] %s\n", i+1, book->id, book->title);
        printf("   Author: %s | Category: %s | Status: %s\n", 
               book->author, book->category, 
               book->available ? "Available" : "Checked Out");
    }
    
    if (resultCount > 50) {
        printf("\n... and %d more results (showing first 50)\n", resultCount - 50);
    }
}

void viewBookDetails() {
    char id[MAX_ID_LEN];
    Book *book;
    
    clearScreen();
    printf("\n==========================================================\n");
    printf("                  VIEW BOOK DETAILS                       \n");
    printf("==========================================================\n\n");
    
    printf("Enter Book ID: ");
    scanf("%s", id);
    getchar();
    
    book = hashSearch(id);
    
    if (book == NULL) {
        printf("\nBook not found!\n");
    } else {
        displayBookDetails(book);
    }
    
    pauseScreen();
}

void searchMenu() {
    int choice, results[MAX_BOOKS], resultCount = 0;
    char query[MAX_TITLE_LEN];
    
    clearScreen();
    printf("\n==========================================================\n");
    printf("                    SEARCH BOOKS                          \n");
    printf("==========================================================\n\n");
    printf("  1. Search by Title\n");
    printf("  2. Search by Author\n");
    printf("  3. Search by Category\n");
    printf("  4. Search by Book ID (Quick Lookup)\n");
    printf("  0. Back to Main Menu\n");
    printf("\n==========================================================\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);
    getchar();
    
    switch(choice) {
        case 1:
            printf("\nEnter title (or partial title): ");
            fgets(query, MAX_TITLE_LEN, stdin);
            query[strcspn(query, "\n")] = 0;
            searchByTitle(query, results, &resultCount);
            displaySearchResults(results, resultCount);
            break;
            
        case 2:
            printf("\nEnter author name: ");
            fgets(query, MAX_AUTHOR_LEN, stdin);
            query[strcspn(query, "\n")] = 0;
            searchByAuthor(query, results, &resultCount);
            displaySearchResults(results, resultCount);
            break;
            
        case 3:
            printf("\nEnter category: ");
            fgets(query, MAX_CATEGORY_LEN, stdin);
            query[strcspn(query, "\n")] = 0;
            searchByCategory(query, results, &resultCount);
            displaySearchResults(results, resultCount);
            break;
            
        case 4:
            printf("\nEnter Book ID: ");
            scanf("%s", query);
            {
                Book *book = hashSearch(query);
                if (book) {
                    displayBookDetails(book);
                } else {
                    printf("\nBook not found!\n");
                }
            }
            break;
            
        case 0:
            return;
            
        default:
            printf("\nInvalid choice!\n");
    }
    
    pauseScreen();
}

void generateLibraryData() {
    int i;
    const char *titles[] = {
        "To Kill a Mockingbird", "1984", "Pride and Prejudice", "The Great Gatsby",
        "Harry Potter and the Sorcerer's Stone", "The Catcher in the Rye",
        "The Hobbit", "Fahrenheit 451", "Jane Eyre", "Animal Farm",
        "Lord of the Flies", "Brave New World", "The Lord of the Rings",
        "Wuthering Heights", "The Chronicles of Narnia", "The Diary of a Young Girl",
        "Crime and Punishment", "The Grapes of Wrath", "Moby Dick", "War and Peace"
    };
    
    const char *authors[] = {
        "Harper Lee", "George Orwell", "Jane Austen", "F. Scott Fitzgerald",
        "J.K. Rowling", "J.D. Salinger", "J.R.R. Tolkien", "Ray Bradbury",
        "Charlotte Bronte", "William Golding", "Aldous Huxley", "C.S. Lewis",
        "Anne Frank", "Fyodor Dostoevsky", "John Steinbeck", "Herman Melville",
        "Leo Tolstoy"
    };
    
    const char *categories[] = {
        "Fiction", "Classic", "Fantasy", "Science Fiction", "Drama",
        "Adventure", "Romance", "Mystery", "Historical", "Biography"
    };
    
    int titleCount = sizeof(titles) / sizeof(titles[0]);
    int authorCount = sizeof(authors) / sizeof(authors[0]);
    int categoryCount = sizeof(categories) / sizeof(categories[0]);
    
    printf("\nGenerating sample library data...\n");
    
    for (i = 0; i < 50 && bookCount < MAX_BOOKS; i++) {
        sprintf(books[bookCount].id, "BOOK%05d", bookCount + 1);
        strcpy(books[bookCount].title, titles[i % titleCount]);
        strcpy(books[bookCount].author, authors[i % authorCount]);
        sprintf(books[bookCount].isbn, "978-%d-%d", 1000000 + i, 1000 + i);
        strcpy(books[bookCount].category, categories[i % categoryCount]);
        books[bookCount].year = 1950 + (i * 3) % 70;
        books[bookCount].available = (i % 3 != 0);
        
        if (!books[bookCount].available) {
            sprintf(books[bookCount].borrower, "Member%03d", i + 1);
            sprintf(books[bookCount].dueDate, "%02d/%02d/2024", (i % 28) + 1, (i % 12) + 1);
        } else {
            strcpy(books[bookCount].borrower, "N/A");
            strcpy(books[bookCount].dueDate, "N/A");
        }
        
        hashInsert(books[bookCount].id, books[bookCount]);
        trieInsert(trieRoot, books[bookCount].title, bookCount);
        
        bookCount++;
    }
    
    printf("[SUCCESS] Generated %d books in the library!\n", bookCount);
}

void viewStatistics() {
    int availableCount = 0, checkedOutCount = 0, i;
    
    clearScreen();
    printf("\n==========================================================\n");
    printf("                 LIBRARY STATISTICS                       \n");
    printf("==========================================================\n\n");
    
    for (i = 0; i < bookCount; i++) {
        if (books[i].available) {
            availableCount++;
        } else {
            checkedOutCount++;
        }
    }
    
    printf("  Total Books in Library    : %d\n", bookCount);
    printf("  Books Available           : %d (%.1f%%)\n", 
           availableCount, (availableCount * 100.0) / bookCount);
    printf("  Books Checked Out         : %d (%.1f%%)\n", 
           checkedOutCount, (checkedOutCount * 100.0) / bookCount);
    printf("  Maximum Capacity          : %d books\n", MAX_BOOKS);
    printf("  Remaining Capacity        : %d books\n", MAX_BOOKS - bookCount);
    
    printf("\n==========================================================\n");
    
    pauseScreen();
}

void viewOverdueBooks() {
    int i, overdueCount = 0;
    
    clearScreen();
    printf("\n==========================================================\n");
    printf("                  OVERDUE BOOKS                           \n");
    printf("==========================================================\n\n");
    
    printf("NOTE: This is a demo feature. In a real system, this would\n");
    printf("check against today's date and show genuinely overdue books.\n\n");
    
    printf("Currently Checked Out Books:\n");
    printf("----------------------------------------------------------\n");
    
    for (i = 0; i < bookCount; i++) {
        if (!books[i].available) {
            overdueCount++;
            printf("\n%d. [%s] %s\n", overdueCount, books[i].id, books[i].title);
            printf("   Borrower: %s\n", books[i].borrower);
            printf("   Due Date: %s\n", books[i].dueDate);
        }
    }
    
    if (overdueCount == 0) {
        printf("\nNo books are currently checked out!\n");
    }
    
    pauseScreen();
}

/* ==================== MAIN MENU ==================== */

void mainMenu() {
    int choice;
    
    while (1) {
        clearScreen();
        printf("\n");
        printf("==========================================================\n");
        printf("                                                          \n");
        printf("         LIBRARY MANAGEMENT SYSTEM                        \n");
        printf("                                                          \n");
        printf("==========================================================\n");
        printf("\n");
        printf("  CATALOG MANAGEMENT\n");
        printf("  ------------------\n");
        printf("  1. Add New Book to Library\n");
        printf("  2. Search Books\n");
        printf("  3. View Book Details\n");
        printf("\n");
        printf("  CIRCULATION\n");
        printf("  -----------\n");
        printf("  4. Check Out Book\n");
        printf("  5. Return Book\n");
        printf("  6. View Overdue Books\n");
        printf("\n");
        printf("  REPORTS\n");
        printf("  -------\n");
        printf("  7. Library Statistics\n");
        printf("\n");
        printf("  8. Load Sample Library Data\n");
        printf("  0. Exit System\n");
        printf("\n");
        printf("==========================================================\n");
        printf("Enter your choice: ");
        
        if (scanf("%d", &choice) != 1) {
            while(getchar() != '\n');
            printf("\nInvalid input! Please enter a number.\n");
            pauseScreen();
            continue;
        }
        getchar();
        
        switch(choice) {
            case 1:
                addNewBook();
                break;
            case 2:
                searchMenu();
                break;
            case 3:
                viewBookDetails();
                break;
            case 4:
                checkoutBook();
                break;
            case 5:
                returnBook();
                break;
            case 6:
                viewOverdueBooks();
                break;
            case 7:
                viewStatistics();
                break;
            case 8:
                generateLibraryData();
                pauseScreen();
                break;
            case 0:
                clearScreen();
                printf("\n");
                printf("==========================================================\n");
                printf("    Thank you for using the Library Management System!   \n");
                printf("                   Goodbye!                               \n");
                printf("==========================================================\n\n");
                return;
            default:
                printf("\nInvalid choice! Please try again.\n");
                pauseScreen();
        }
    }
}

/* ==================== MAIN FUNCTION ==================== */

int main() {
    int i;
    
    srand(time(NULL));
    
    /* Initialize data structures */
    trieRoot = createTrieNode();
    for (i = 0; i < HASH_TABLE_SIZE; i++)
        hashTable[i] = NULL;
    
    clearScreen();
    printf("\n");
    printf("==========================================================\n");
    printf("                                                          \n");
    printf("        WELCOME TO LIBRARY MANAGEMENT SYSTEM              \n");
    printf("                                                          \n");
    printf("  A professional system for managing your library         \n");
    printf("  catalog, circulation, and member services.              \n");
    printf("                                                          \n");
    printf("==========================================================\n");
    
    printf("\n\nPress Enter to start...");
    getchar();
    
    mainMenu();
    
    return 0;
}
