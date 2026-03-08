#include <stdio.h>
#include "library.h"

void books_menu() {
    int choice;
    do {
        printf("\n--- Books ---\n");
        printf("1. Add book\n2. View all\n3. Search\n4. Delete\n0. Back\n");
        printf("Choice: "); scanf("%d", &choice);
        switch (choice) {
            case 1: add_book(); break;
            case 2: view_books(); break;
            case 3: search_book(); break;
            case 4: delete_book(); break;
            case 0: break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 0);
}

void students_menu() {
    int choice;
    do {
        printf("\n--- Students ---\n");
        printf("1. Add student\n2. View all\n3. Search\n4. Delete\n0. Back\n");
        printf("Choice: "); scanf("%d", &choice);
        switch (choice) {
            case 1: add_student(); break;
            case 2: view_students(); break;
            case 3: search_student(); break;
            case 4: delete_student(); break;
            case 0: break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 0);
}

void borrows_menu() {
    int choice;
    do {
        printf("\n--- Borrow ---\n");
        printf("1. Issue book\n2. Return book\n3. View active loans\n0. Back\n");
        printf("Choice: "); scanf("%d", &choice);
        switch (choice) {
            case 1: issue_book(); break;
            case 2: return_book(); break;
            case 3: view_active_loans(); break;
            case 0: break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 0);
}

void main_menu() {
    int choice;
    printf("\n=== Student Library System ===\n");
    do {
        printf("\n1. Books\n2. Students\n3. Borrow\n4. Exit\n");
        printf("Choice: "); scanf("%d", &choice);
        switch (choice) {
            case 1: books_menu(); break;
            case 2: students_menu(); break;
            case 3: borrows_menu(); break;
            case 4: printf("Goodbye.\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 4);
}
