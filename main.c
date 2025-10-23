#include <stdio.h>
#include <string.h>
#include <ctype.h>

const int max_students = 50;
const int max_subjects = 5;

struct Student {
    int id;
    char name[50];
    float grades[5];
    float average;
};

int student_count = 0;
int next_id = 1;
struct Student students[50];
//name only letters
int is_valid_name(const char *name) {
    for (int i = 0; name[i] != '\0'; i++) {
        if (!isalpha(name[i]) && name[i] != ' ') {
            return 0;
        }
    }
    return 1;
}
//don't accept the same name
int is_duplicate_name(const char *name) {
    for (int i = 0; i < student_count; i++) {
        if (strcmp(students[i].name, name) == 0) {
            return 1;
        }
    }
    return 0;
}

void add_student() {
    if (student_count >= max_students) {
        printf("Cannot add more students.\n");
        return;
    }

    char temp_name[50];
    printf("Enter student name: ");
    scanf(" %[^\n]", temp_name);

    if (!is_valid_name(temp_name)) {
        printf("Invalid name. Only letters and spaces are allowed.\n");
        return;
    }

    if (is_duplicate_name(temp_name)) {
        printf("This name already exists. Please enter a unique name.\n");
        return;
    }

    strcpy(students[student_count].name, temp_name);
    students[student_count].id = next_id++;

    for (int i = 0; i < max_subjects; i++) {
        students[student_count].grades[i] = -1;
    }

    students[student_count].average = 0;
    printf("Student added successfully! Your ID is: %d\n", students[student_count].id);
    student_count++;
}

void enter_grades() {
    int id, found = 0;
    printf("Enter student ID: ");
    scanf("%d", &id);

    for (int i = 0; i < student_count; i++) {
        if (students[i].id == id) {
            printf("Enter %d grades:\n", max_subjects);
            float sum = 0;
            for (int j = 0; j < max_subjects; j++) {
                printf("Grade %d: ", j + 1);
                scanf("%f", &students[i].grades[j]);
                sum += students[i].grades[j];
            }
            students[i].average = sum / max_subjects;
            found = 1;
            printf("Grades saved.\n");
            break;
        }
    }

    if (!found) {
        printf("Student not found.\n");
    }
}

void search_student() {
    char search_name[50];
    int found = 0;

    printf("Enter student name to search: ");
    scanf(" %[^\n]", search_name);

    for (int i = 0; i < student_count; i++) {
        if (strcmp(students[i].name, search_name) == 0) {
            printf("Student found!\n");
            printf("ID: %d\n", students[i].id);
            printf("Name: %s\n", students[i].name);
            printf("Grades: ");
            for (int j = 0; j < max_subjects; j++) {
                printf("%.1f ", students[i].grades[j]);
            }
            printf("\nAverage: %.2f\n", students[i].average);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Student not found.\n");
    }
}

void view_report() {
    if (student_count == 0) {
        printf("There is no information to display.\n");
        return;
    }

    printf("Class Report:\n");
    printf("ID\tName\t\tAverage\n");

    for (int i = 0; i < student_count; i++) {
        printf("%d\t%s\t\t%.2f\n", students[i].id, students[i].name, students[i].average);
    }
}

int main() {
    int choice;

    while (1) {
        printf("\n=== Student Management System ===\n");
        printf("1. Add New Student\n");
        printf("2. Enter Grades for a Student\n");
        printf("3. Search for a Student by Name\n");
        printf("4. View Class Report\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_student();
                break;
            case 2:
                enter_grades();
                break;
            case 3:
                search_student();
                break;
            case 4:
                view_report();
                break;
            case 5:
                printf("Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}
