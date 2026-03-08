#include <stdio.h>
#include "library.h"

Book books[MAX_BOOKS];
int book_count = 0;

Student students[MAX_STUDENTS];
int student_count = 0;

Borrow borrows[MAX_BORROWS];
int borrow_count = 0;

int main() {
    load_all();
    main_menu();
    save_all();
    return 0;
}
