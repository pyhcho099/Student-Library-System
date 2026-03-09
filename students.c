#include <stdio.h>
#include <string.h>
#include "library.h"

static int next_student_id() {
    int max = 0, i;
    for (i = 0; i < student_count; i++)
        if (students[i].id > max) max = students[i].id;
    return max + 1;
}

void add_student() {
    if (student_count >= MAX_STUDENTS) {
        printf("Error: student limit reached.\n");
        return;
    }
    Student s;
    s.id = next_student_id();
    printf("Name: "); scanf(" %99[^\n]", s.name);
    printf("Student ID: "); scanf(" %19s", s.student_id);

    int i;
    for (i = 0; i < student_count; i++) {
        if (strcmp(students[i].student_id, s.student_id) == 0) {
            printf("Error: student ID already exists.\n");
            return;
        }
    }

    students[student_count++] = s;
    save_all();
    printf("Student added (ID: %d).\n", s.id);
}

void view_students() {
    if (student_count == 0) { printf("No students found.\n"); return; }
    printf("\n%-5s %-30s %s\n", "ID", "Name", "Student ID");
    printf("%-5s %-30s %s\n", "---", "----", "----------");
    int i;
    for (i = 0; i < student_count; i++)
        printf("%-5d %-30s %s\n",
               students[i].id, students[i].name, students[i].student_id);
}

void search_student() {
    char query[100];
    printf("Search (name/student ID): "); scanf(" %99[^\n]", query);
    int found = 0, i;
    for (i = 0; i < student_count; i++) {
        if (strstr(students[i].name, query) ||
            strstr(students[i].student_id, query)) {
            printf("[%d] %s (Student ID: %s)\n",
                   students[i].id, students[i].name, students[i].student_id);
            found++;
        }
    }
    if (!found) printf("No students matched '%s'.\n", query);
}

void delete_student() {
    int id, i;
    printf("Student record ID to delete: "); scanf("%d", &id);
    for (i = 0; i < student_count; i++) {
        if (students[i].id == id) {
            int j;
            for (j = 0; j < borrow_count; j++) {
                if (borrows[j].student_id == id && !borrows[j].returned) {
                    printf("Error: student has active loans, cannot delete.\n");
                    return;
                }
            }
            students[i] = students[--student_count];
            save_all();
            printf("Student deleted.\n");
            return;
        }
    }
    printf("Student record ID %d not found.\n", id);
}
