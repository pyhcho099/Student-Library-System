#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include "library.h"
#include "tui.h"

/* ── Books ───────────────────────────────────────────────────── */

static void ui_add_book(void) {
    tui_clear();
    tui_header("  ADD BOOK  ");

    if (book_count >= MAX_BOOKS) {
        tui_msg_error("Book limit reached.");
        tui_pause(NULL); return;
    }

    Book b;
    b.id = 1;
    for (int i = 0; i < book_count; i++)
        if (books[i].id >= b.id) b.id = books[i].id + 1;

    CURSOR_POS(6, 3);  tui_input("Title",    b.title,  sizeof(b.title));
    CURSOR_POS(8, 3);  tui_input("Author",   b.author, sizeof(b.author));
    CURSOR_POS(10, 3); tui_input("ISBN",     b.isbn,   sizeof(b.isbn));

    for (int i = 0; i < book_count; i++) {
        if (strcmp(books[i].isbn, b.isbn) == 0) {
            tui_msg_error("ISBN already exists.");
            tui_pause(NULL); return;
        }
    }

    CURSOR_POS(12, 3); b.quantity = tui_input_int("Quantity");

    books[book_count++] = b;
    save_all();
    char msg[64];
    snprintf(msg, sizeof(msg), "Book added successfully (ID: %d)", b.id);
    tui_msg_success(msg);
    tui_pause(NULL);
}

static void ui_view_books(void) {
    tui_clear();
    tui_header("  ALL BOOKS  ");
    CURSOR_POS(5, 1);

    if (book_count == 0) {
        CURSOR_POS(7, 3); printf(CLR_DIM "No books in the system." RESET);
        tui_pause(NULL); return;
    }

    const char *cols[] = {"ID", "Title", "Author", "ISBN", "Qty"};
    const int   wids[] = {4, 26, 20, 16, 4};
    printf("\n");
    tui_table_header(cols, wids, 5);

    for (int i = 0; i < book_count; i++) {
        char sid[8], sqty[8];
        snprintf(sid,  sizeof(sid),  "%d", books[i].id);
        snprintf(sqty, sizeof(sqty), "%d", books[i].quantity);
        const char *vals[] = {sid, books[i].title, books[i].author, books[i].isbn, sqty};
        tui_table_row(vals, wids, 5, 0);
    }
    tui_statusbar(" Press any key to go back");
    tui_pause(NULL);
}

static void ui_search_book(void) {
    tui_clear();
    tui_header("  SEARCH BOOKS  ");
    CURSOR_POS(6, 3);

    char query[100];
    tui_input("Search (title / author / ISBN)", query, sizeof(query));
    printf("\n");

    const char *cols[] = {"ID", "Title", "Author", "ISBN", "Qty"};
    const int   wids[] = {4, 26, 20, 16, 4};
    tui_table_header(cols, wids, 5);

    int found = 0;
    for (int i = 0; i < book_count; i++) {
        if (strstr(books[i].title,  query) ||
            strstr(books[i].author, query) ||
            strstr(books[i].isbn,   query)) {
            char sid[8], sqty[8];
            snprintf(sid,  sizeof(sid),  "%d", books[i].id);
            snprintf(sqty, sizeof(sqty), "%d", books[i].quantity);
            const char *vals[] = {sid, books[i].title, books[i].author, books[i].isbn, sqty};
            tui_table_row(vals, wids, 5, 0);
            found++;
        }
    }
    if (!found) tui_msg_warn("No books matched your search.");
    tui_pause(NULL);
}

static void ui_delete_book(void) {
    tui_clear();
    tui_header("  DELETE BOOK  ");
    CURSOR_POS(6, 3);

    int id = tui_input_int("Book ID to delete");

    for (int i = 0; i < book_count; i++) {
        if (books[i].id == id) {
            for (int j = 0; j < borrow_count; j++) {
                if (borrows[j].book_id == id && !borrows[j].returned) {
                    tui_msg_error("Cannot delete: book has active loans.");
                    tui_pause(NULL); return;
                }
            }
            char msg[120];
            snprintf(msg, sizeof(msg), "Delete \"%s\"?", books[i].title);
            if (!tui_confirm(msg)) { tui_pause("Cancelled. Press any key..."); return; }
            books[i] = books[--book_count];
            save_all();
            tui_msg_success("Book deleted.");
            tui_pause(NULL); return;
        }
    }
    tui_msg_error("Book ID not found.");
    tui_pause(NULL);
}

void books_menu(void) {
    const char *items[] = {"Add Book", "View All Books", "Search Books", "Delete Book", "<- Back"};
    while (1) {
        int sel = tui_menu("  BOOKS  ", items, 5);
        if (sel < 0 || sel == 4) return;
        switch (sel) {
            case 0: ui_add_book();    break;
            case 1: ui_view_books();  break;
            case 2: ui_search_book(); break;
            case 3: ui_delete_book(); break;
        }
    }
}

/* ── Students ────────────────────────────────────────────────── */

static void ui_add_student(void) {
    tui_clear();
    tui_header("  ADD STUDENT  ");

    if (student_count >= MAX_STUDENTS) {
        tui_msg_error("Student limit reached.");
        tui_pause(NULL); return;
    }

    Student s;
    s.id = 1;
    for (int i = 0; i < student_count; i++)
        if (students[i].id >= s.id) s.id = students[i].id + 1;

    CURSOR_POS(6, 3); tui_input("Full Name",   s.name,       sizeof(s.name));
    CURSOR_POS(8, 3); tui_input("Student ID",  s.student_id, sizeof(s.student_id));

    for (int i = 0; i < student_count; i++) {
        if (strcmp(students[i].student_id, s.student_id) == 0) {
            tui_msg_error("Student ID already exists.");
            tui_pause(NULL); return;
        }
    }

    students[student_count++] = s;
    save_all();
    char msg[64];
    snprintf(msg, sizeof(msg), "Student added (Record ID: %d)", s.id);
    tui_msg_success(msg);
    tui_pause(NULL);
}

static void ui_view_students(void) {
    tui_clear();
    tui_header("  ALL STUDENTS  ");
    CURSOR_POS(5, 1);

    if (student_count == 0) {
        CURSOR_POS(7, 3); printf(CLR_DIM "No students in the system." RESET);
        tui_pause(NULL); return;
    }

    const char *cols[] = {"ID", "Name", "Student ID"};
    const int   wids[] = {4, 32, 20};
    printf("\n");
    tui_table_header(cols, wids, 3);

    for (int i = 0; i < student_count; i++) {
        char sid[8];
        snprintf(sid, sizeof(sid), "%d", students[i].id);
        const char *vals[] = {sid, students[i].name, students[i].student_id};
        tui_table_row(vals, wids, 3, 0);
    }
    tui_pause(NULL);
}

static void ui_search_student(void) {
    tui_clear();
    tui_header("  SEARCH STUDENTS  ");
    CURSOR_POS(6, 3);

    char query[100];
    tui_input("Search (name / student ID)", query, sizeof(query));
    printf("\n");

    const char *cols[] = {"ID", "Name", "Student ID"};
    const int   wids[] = {4, 32, 20};
    tui_table_header(cols, wids, 3);

    int found = 0;
    for (int i = 0; i < student_count; i++) {
        if (strstr(students[i].name,       query) ||
            strstr(students[i].student_id, query)) {
            char sid[8];
            snprintf(sid, sizeof(sid), "%d", students[i].id);
            const char *vals[] = {sid, students[i].name, students[i].student_id};
            tui_table_row(vals, wids, 3, 0);
            found++;
        }
    }
    if (!found) tui_msg_warn("No students matched your search.");
    tui_pause(NULL);
}

static void ui_delete_student(void) {
    tui_clear();
    tui_header("  DELETE STUDENT  ");
    CURSOR_POS(6, 3);

    int id = tui_input_int("Student record ID to delete");

    for (int i = 0; i < student_count; i++) {
        if (students[i].id == id) {
            for (int j = 0; j < borrow_count; j++) {
                if (borrows[j].student_id == id && !borrows[j].returned) {
                    tui_msg_error("Cannot delete: student has active loans.");
                    tui_pause(NULL); return;
                }
            }
            char msg[120];
            snprintf(msg, sizeof(msg), "Delete student \"%s\"?", students[i].name);
            if (!tui_confirm(msg)) { tui_pause("Cancelled. Press any key..."); return; }
            students[i] = students[--student_count];
            save_all();
            tui_msg_success("Student deleted.");
            tui_pause(NULL); return;
        }
    }
    tui_msg_error("Student record ID not found.");
    tui_pause(NULL);
}

void students_menu(void) {
    const char *items[] = {"Add Student", "View All Students", "Search Students", "Delete Student", "<- Back"};
    while (1) {
        int sel = tui_menu("  STUDENTS  ", items, 5);
        if (sel < 0 || sel == 4) return;
        switch (sel) {
            case 0: ui_add_student();    break;
            case 1: ui_view_students();  break;
            case 2: ui_search_student(); break;
            case 3: ui_delete_student(); break;
        }
    }
}

/* ── Borrows ─────────────────────────────────────────────────── */

static void ui_issue_book(void) {
    tui_clear();
    tui_header("  ISSUE BOOK  ");

    CURSOR_POS(6,  3); int book_id    = tui_input_int("Book ID");
    CURSOR_POS(8,  3); int student_id = tui_input_int("Student record ID");

    Book *b = NULL;
    for (int i = 0; i < book_count; i++)
        if (books[i].id == book_id) { b = &books[i]; break; }
    if (!b)               { tui_msg_error("Book ID not found.");        tui_pause(NULL); return; }
    if (b->quantity <= 0) { tui_msg_error("No copies available.");      tui_pause(NULL); return; }

    int sfound = 0;
    for (int i = 0; i < student_count; i++)
        if (students[i].id == student_id) { sfound = 1; break; }
    if (!sfound)          { tui_msg_error("Student ID not found.");     tui_pause(NULL); return; }

    for (int i = 0; i < borrow_count; i++) {
        if (borrows[i].book_id    == book_id &&
            borrows[i].student_id == student_id &&
            !borrows[i].returned) {
            tui_msg_error("Student already has this book.");
            tui_pause(NULL); return;
        }
    }

    Borrow br;
    br.id = 1;
    for (int i = 0; i < borrow_count; i++)
        if (borrows[i].id >= br.id) br.id = borrows[i].id + 1;
    br.book_id    = book_id;
    br.student_id = student_id;
    br.returned   = 0;

    time_t now = time(NULL);
    strftime(br.borrow_date, sizeof(br.borrow_date), "%Y-%m-%d", localtime(&now));
    time_t due = now + (14 * 24 * 3600);
    strftime(br.due_date,    sizeof(br.due_date),    "%Y-%m-%d", localtime(&due));

    b->quantity--;
    borrows[borrow_count++] = br;
    save_all();

    char msg[80];
    snprintf(msg, sizeof(msg), "Book issued! Due date: %s", br.due_date);
    tui_msg_success(msg);
    tui_pause(NULL);
}

static void ui_return_book(void) {
    tui_clear();
    tui_header("  RETURN BOOK  ");

    CURSOR_POS(6, 3); int book_id    = tui_input_int("Book ID");
    CURSOR_POS(8, 3); int student_id = tui_input_int("Student record ID");

    for (int i = 0; i < borrow_count; i++) {
        if (borrows[i].book_id    == book_id &&
            borrows[i].student_id == student_id &&
            !borrows[i].returned) {
            borrows[i].returned = 1;
            for (int j = 0; j < book_count; j++)
                if (books[j].id == book_id) { books[j].quantity++; break; }
            save_all();
            tui_msg_success("Book returned successfully.");
            tui_pause(NULL); return;
        }
    }
    tui_msg_error("No active loan found for this combination.");
    tui_pause(NULL);
}

static void ui_view_loans(void) {
    tui_clear();
    tui_header("  ACTIVE LOANS  ");
    CURSOR_POS(5, 1);

    const char *cols[] = {"ID", "Book", "Student", "Borrowed", "Due"};
    const int   wids[] = {4, 24, 20, 12, 12};
    printf("\n");
    tui_table_header(cols, wids, 5);

    int found = 0;
    for (int i = 0; i < borrow_count; i++) {
        if (!borrows[i].returned) {
            char *btitle = "Unknown", *sname = "Unknown";
            for (int j = 0; j < book_count; j++)
                if (books[j].id    == borrows[i].book_id)    { btitle = books[j].title;  break; }
            for (int j = 0; j < student_count; j++)
                if (students[j].id == borrows[i].student_id) { sname  = students[j].name; break; }

            char sid[8];
            snprintf(sid, sizeof(sid), "%d", borrows[i].id);
            const char *vals[] = {sid, btitle, sname,
                                  borrows[i].borrow_date, borrows[i].due_date};
            tui_table_row(vals, wids, 5, 0);
            found++;
        }
    }
    if (!found) { CURSOR_POS(8, 3); printf(CLR_DIM "No active loans." RESET); }
    tui_pause(NULL);
}

void borrows_menu(void) {
    const char *items[] = {"Issue Book", "Return Book", "View Active Loans", "<- Back"};
    while (1) {
        int sel = tui_menu("  BORROW  ", items, 4);
        if (sel < 0 || sel == 3) return;
        switch (sel) {
            case 0: ui_issue_book();  break;
            case 1: ui_return_book(); break;
            case 2: ui_view_loans();  break;
        }
    }
}

/* ── Main menu ───────────────────────────────────────────────── */

void main_menu(void) {
    tui_init();
    tui_splash();

    const char *items[] = {"Books", "Students", "Borrow / Return", "Exit"};
    while (1) {
        int sel = tui_menu("  MAIN MENU  ", items, 4);
        if (sel < 0 || sel == 3) {
            tui_clear();
            CURSOR_POS(12, 16);
            printf(CLR_TITLE "Thank you for using Student Library System!" RESET "\n\n");
            tui_cleanup();
            return;
        }
        switch (sel) {
            case 0: books_menu();    break;
            case 1: students_menu(); break;
            case 2: borrows_menu();  break;
        }
    }
}
