#ifndef LIBRARY_H
#define LIBRARY_H

#define MAX_BOOKS 500
#define MAX_STUDENTS 500
#define MAX_BORROWS 1000

#define BOOKS_FILE "books.csv"
#define STUDENTS_FILE "students.csv"
#define BORROWS_FILE "borrows.csv"

typedef struct {
    int id;
    char title[100];
    char author[100];
    char isbn[20];
    int quantity;
} Book;

typedef struct {
    int id;
    char name[100];
    char student_id[20];
} Student;

typedef struct {
    int id;
    int book_id;
    int student_id;
    char borrow_date[12];
    char due_date[12];
    int returned;
} Borrow;

extern Book books[MAX_BOOKS];
extern int book_count;

extern Student students[MAX_STUDENTS];
extern int student_count;

extern Borrow borrows[MAX_BORROWS];
extern int borrow_count;

void load_all();
void save_all();

void add_book();
void view_books();
void search_book();
void delete_book();

void add_student();
void view_students();
void search_student();
void delete_student();

void issue_book();
void return_book();
void view_active_loans();

void books_menu();
void students_menu();
void borrows_menu();
void main_menu();

#endif
