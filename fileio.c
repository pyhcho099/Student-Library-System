#include <stdio.h>
#include <string.h>
#include "library.h"

void load_all() {
    FILE *f;

    book_count = 0;
    f = fopen(BOOKS_FILE, "r");
    if (f) {
        while (book_count < MAX_BOOKS &&
               fscanf(f, "%d,%99[^,],%99[^,],%19[^,],%d\n",
                      &books[book_count].id,
                      books[book_count].title,
                      books[book_count].author,
                      books[book_count].isbn,
                      &books[book_count].quantity) == 5) {
            book_count++;
        }
        fclose(f);
    }

    student_count = 0;
    f = fopen(STUDENTS_FILE, "r");
    if (f) {
        while (student_count < MAX_STUDENTS &&
               fscanf(f, "%d,%99[^,],%19[^\n]\n",
                      &students[student_count].id,
                      students[student_count].name,
                      students[student_count].student_id) == 3) {
            student_count++;
        }
        fclose(f);
    }

    borrow_count = 0;
    f = fopen(BORROWS_FILE, "r");
    if (f) {
        while (borrow_count < MAX_BORROWS &&
               fscanf(f, "%d,%d,%d,%11[^,],%11[^,],%d\n",
                      &borrows[borrow_count].id,
                      &borrows[borrow_count].book_id,
                      &borrows[borrow_count].student_id,
                      borrows[borrow_count].borrow_date,
                      borrows[borrow_count].due_date,
                      &borrows[borrow_count].returned) == 6) {
            borrow_count++;
        }
        fclose(f);
    }
}

void save_all() {
    FILE *f;
    int i;

    f = fopen(BOOKS_FILE, "w");
    if (f) {
        for (i = 0; i < book_count; i++)
            fprintf(f, "%d,%s,%s,%s,%d\n",
                    books[i].id, books[i].title,
                    books[i].author, books[i].isbn, books[i].quantity);
        fclose(f);
    }

    f = fopen(STUDENTS_FILE, "w");
    if (f) {
        for (i = 0; i < student_count; i++)
            fprintf(f, "%d,%s,%s\n",
                    students[i].id, students[i].name, students[i].student_id);
        fclose(f);
    }

    f = fopen(BORROWS_FILE, "w");
    if (f) {
        for (i = 0; i < borrow_count; i++)
            fprintf(f, "%d,%d,%d,%s,%s,%d\n",
                    borrows[i].id, borrows[i].book_id,
                    borrows[i].student_id, borrows[i].borrow_date,
                    borrows[i].due_date, borrows[i].returned);
        fclose(f);
    }
}
