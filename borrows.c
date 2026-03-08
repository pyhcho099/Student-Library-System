#include <stdio.h>
#include <string.h>
#include <time.h>
#include "library.h"

static void today_str(char *buf) {
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    strftime(buf, 12, "%Y-%m-%d", tm);
}

static void due_str(char *buf) {
    time_t t = time(NULL) + (14 * 24 * 3600);
    struct tm *tm = localtime(&t);
    strftime(buf, 12, "%Y-%m-%d", tm);
}

static int next_borrow_id() {
    int max = 0, i;
    for (i = 0; i < borrow_count; i++)
        if (borrows[i].id > max) max = borrows[i].id;
    return max + 1;
}

void issue_book() {
    int book_id, student_id, i;
    printf("Book ID: "); scanf("%d", &book_id);
    printf("Student record ID: "); scanf("%d", &student_id);

    Book *b = NULL;
    for (i = 0; i < book_count; i++)
        if (books[i].id == book_id) { b = &books[i]; break; }
    if (!b) { printf("Book ID %d not found.\n", book_id); return; }
    if (b->quantity <= 0) { printf("Error: no copies available.\n"); return; }

    int student_found = 0;
    for (i = 0; i < student_count; i++)
        if (students[i].id == student_id) { student_found = 1; break; }
    if (!student_found) { printf("Student ID %d not found.\n", student_id); return; }

    for (i = 0; i < borrow_count; i++) {
        if (borrows[i].book_id == book_id &&
            borrows[i].student_id == student_id &&
            !borrows[i].returned) {
            printf("Error: student already has this book.\n");
            return;
        }
    }

    Borrow br;
    br.id = next_borrow_id();
    br.book_id = book_id;
    br.student_id = student_id;
    today_str(br.borrow_date);
    due_str(br.due_date);
    br.returned = 0;

    b->quantity--;
    borrows[borrow_count++] = br;
    save_all();
    printf("Book issued. Due: %s\n", br.due_date);
}

void return_book() {
    int book_id, student_id, i;
    printf("Book ID: "); scanf("%d", &book_id);
    printf("Student record ID: "); scanf("%d", &student_id);

    for (i = 0; i < borrow_count; i++) {
        if (borrows[i].book_id == book_id &&
            borrows[i].student_id == student_id &&
            !borrows[i].returned) {
            borrows[i].returned = 1;
            int j;
            for (j = 0; j < book_count; j++)
                if (books[j].id == book_id) { books[j].quantity++; break; }
            save_all();
            printf("Book returned successfully.\n");
            return;
        }
    }
    printf("No active loan found for this book/student combination.\n");
}

void view_active_loans() {
    int found = 0, i;
    printf("\n%-5s %-30s %-25s %-12s %s\n",
           "ID", "Book", "Student", "Borrowed", "Due");
    printf("%-5s %-30s %-25s %-12s %s\n",
           "---", "----", "-------", "--------", "---");
    for (i = 0; i < borrow_count; i++) {
        if (!borrows[i].returned) {
            char *book_title = "Unknown";
            char *student_name = "Unknown";
            int j;
            for (j = 0; j < book_count; j++)
                if (books[j].id == borrows[i].book_id)
                    { book_title = books[j].title; break; }
            for (j = 0; j < student_count; j++)
                if (students[j].id == borrows[i].student_id)
                    { student_name = students[j].name; break; }
            printf("%-5d %-30s %-25s %-12s %s\n",
                   borrows[i].id, book_title, student_name,
                   borrows[i].borrow_date, borrows[i].due_date);
            found++;
        }
    }
    if (!found) printf("No active loans.\n");
}
