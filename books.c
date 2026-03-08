#include <stdio.h>
#include <string.h>
#include "library.h"

static int next_book_id() {
    int max = 0, i;
    for (i = 0; i < book_count; i++)
        if (books[i].id > max) max = books[i].id;
    return max + 1;
}

void add_book() {
    if (book_count >= MAX_BOOKS) {
        printf("Error: book limit reached.\n");
        return;
    }
    Book b;
    b.id = next_book_id();
    printf("Title: "); scanf(" %99[^\n]", b.title);
    printf("Author: "); scanf(" %99[^\n]", b.author);
    printf("ISBN: "); scanf(" %19s", b.isbn);

    int i;
    for (i = 0; i < book_count; i++) {
        if (strcmp(books[i].isbn, b.isbn) == 0) {
            printf("Error: ISBN already exists.\n");
            return;
        }
    }

    printf("Quantity: "); scanf("%d", &b.quantity);
    books[book_count++] = b;
    save_all();
    printf("Book added (ID: %d).\n", b.id);
}

void view_books() {
    if (book_count == 0) { printf("No books found.\n"); return; }
    printf("\n%-5s %-30s %-25s %-15s %s\n", "ID", "Title", "Author", "ISBN", "Qty");
    printf("%-5s %-30s %-25s %-15s %s\n", "---", "-----", "------", "----", "---");
    int i;
    for (i = 0; i < book_count; i++)
        printf("%-5d %-30s %-25s %-15s %d\n",
               books[i].id, books[i].title,
               books[i].author, books[i].isbn, books[i].quantity);
}

void search_book() {
    char query[100];
    printf("Search (title/author/ISBN): "); scanf(" %99[^\n]", query);
    int found = 0, i;
    for (i = 0; i < book_count; i++) {
        if (strstr(books[i].title, query) ||
            strstr(books[i].author, query) ||
            strstr(books[i].isbn, query)) {
            printf("[%d] %s by %s (ISBN: %s, Qty: %d)\n",
                   books[i].id, books[i].title,
                   books[i].author, books[i].isbn, books[i].quantity);
            found++;
        }
    }
    if (!found) printf("No books matched '%s'.\n", query);
}

void delete_book() {
    int id, i;
    printf("Book ID to delete: "); scanf("%d", &id);
    for (i = 0; i < book_count; i++) {
        if (books[i].id == id) {
            int j;
            for (j = 0; j < borrow_count; j++) {
                if (borrows[j].book_id == id && !borrows[j].returned) {
                    printf("Error: book has active loans, cannot delete.\n");
                    return;
                }
            }
            books[i] = books[--book_count];
            save_all();
            printf("Book deleted.\n");
            return;
        }
    }
    printf("Book ID %d not found.\n", id);
}
