#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 100
#define MAX_LINE_LEN 256
#define MAX_STUDENTS 1000

typedef struct {
    int student_id;
    char name[MAX_NAME_LEN];
    float gpa;
} Student;

static void trim_newline(char *s) {
    size_t len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) {
        s[len - 1] = '\0';
        len--;
    }
}

static void trim_spaces(char *s) {
    char *start = s;
    while (*start && isspace((unsigned char)*start)) {
        start++;
    }

    if (start != s) {
        memmove(s, start, strlen(start) + 1);
    }

    size_t len = strlen(s);
    while (len > 0 && isspace((unsigned char)s[len - 1])) {
        s[len - 1] = '\0';
        len--;
    }
}

static int parse_student_line(const char *line, Student *student, int line_no) {
    char buffer[MAX_LINE_LEN];
    char *id_str;
    char *name_str;
    char *gpa_str;
    char *endptr;

    strncpy(buffer, line, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0';

    id_str = strtok(buffer, ",");
    name_str = strtok(NULL, ",");
    gpa_str = strtok(NULL, ",");

    if (id_str == NULL || name_str == NULL || gpa_str == NULL || strtok(NULL, ",") != NULL) {
        fprintf(stderr, "Error: Invalid record format at line %d\n", line_no);
        return 0;
    }

    trim_spaces(id_str);
    trim_spaces(name_str);
    trim_spaces(gpa_str);

    long id = strtol(id_str, &endptr, 10);
    if (*endptr != '\0') {
        fprintf(stderr, "Error: Invalid student ID at line %d\n", line_no);
        return 0;
    }

    float gpa = strtof(gpa_str, &endptr);
    if (*endptr != '\0') {
        fprintf(stderr, "Error: Invalid GPA at line %d\n", line_no);
        return 0;
    }

    student->student_id = (int)id;
    strncpy(student->name, name_str, MAX_NAME_LEN - 1);
    student->name[MAX_NAME_LEN - 1] = '\0';
    student->gpa = gpa;

    return 1;
}

static int load_students(const char *filename, Student students[], int *count) {
    FILE *file = fopen(filename, "r");
    char line[MAX_LINE_LEN];
    int line_no = 0;

    if (file == NULL) {
        fprintf(stderr, "Error: File not found: %s\n", filename);
        return 0;
    }

    *count = 0;
    while (fgets(line, sizeof(line), file) != NULL) {
        trim_newline(line);
        line_no++;

        if (line[0] == '\0') {
            continue;
        }

        if (*count >= MAX_STUDENTS) {
            fprintf(stderr, "Error: Too many student records (limit %d)\n", MAX_STUDENTS);
            fclose(file);
            return 0;
        }

        if (!parse_student_line(line, &students[*count], line_no)) {
            fclose(file);
            return 0;
        }

        (*count)++;
    }

    fclose(file);

    if (*count == 0) {
        fprintf(stderr, "Error: No valid student records found in %s\n", filename);
        return 0;
    }

    return 1;
}

static void swap(Student *a, Student *b) {
    Student temp = *a;
    *a = *b;
    *b = temp;
}

static int compare_student(const Student *a, const Student *b, const char *key) {
    if (strcmp(key, "id") == 0) {
        return (a->student_id > b->student_id) - (a->student_id < b->student_id);
    }

    if (a->gpa < b->gpa) return -1;
    if (a->gpa > b->gpa) return 1;
    return 0;
}

static int partition(Student arr[], int low, int high, const char *key) {
    Student pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (compare_student(&arr[j], &pivot, key) <= 0) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }

    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

static void quick_sort(Student arr[], int low, int high, const char *key) {
    if (low < high) {
        int pivot_index = partition(arr, low, high, key);
        quick_sort(arr, low, pivot_index - 1, key);
        quick_sort(arr, pivot_index + 1, high, key);
    }
}

static void to_lowercase(char *s) {
    for (int i = 0; s[i] != '\0'; i++) {
        s[i] = (char)tolower((unsigned char)s[i]);
    }
}

static int is_numeric(const char *s) {
    if (*s == '\0') {
        return 0;
    }

    for (int i = 0; s[i] != '\0'; i++) {
        if (!isdigit((unsigned char)s[i])) {
            return 0;
        }
    }
    return 1;
}

static int search_students(const Student students[], int count, const char *keyword, Student results[]) {
    int found = 0;

    if (is_numeric(keyword)) {
        int target_id = atoi(keyword);
        for (int i = 0; i < count; i++) {
            if (students[i].student_id == target_id) {
                results[found++] = students[i];
            }
        }
    } else {
        char key_lower[MAX_NAME_LEN];
        strncpy(key_lower, keyword, sizeof(key_lower) - 1);
        key_lower[sizeof(key_lower) - 1] = '\0';
        to_lowercase(key_lower);

        for (int i = 0; i < count; i++) {
            char name_lower[MAX_NAME_LEN];
            strncpy(name_lower, students[i].name, sizeof(name_lower) - 1);
            name_lower[sizeof(name_lower) - 1] = '\0';
            to_lowercase(name_lower);

            if (strstr(name_lower, key_lower) != NULL) {
                results[found++] = students[i];
            }
        }
    }

    return found;
}

static void display_students(const Student students[], int count) {
    if (count == 0) {
        printf("No student match found.\n");
        return;
    }

    printf("\nResults:\n");
    for (int i = 0; i < count; i++) {
        printf("- ID: %d, Name: %s, GPA: %.2f\n", students[i].student_id, students[i].name, students[i].gpa);
    }
}

int main(void) {
    Student students[MAX_STUDENTS];
    Student results[MAX_STUDENTS];
    int count = 0;
    char query[MAX_NAME_LEN];

    if (!load_students("students.txt", students, &count)) {
        return 1;
    }

    quick_sort(students, 0, count - 1, "id");

    while (1) {
        printf("Enter student name or ID (or 'exit'): ");
        if (fgets(query, sizeof(query), stdin) == NULL) {
            printf("\nGoodbye!\n");
            break;
        }

        trim_newline(query);
        trim_spaces(query);

        if (strcmp(query, "exit") == 0) {
            printf("Goodbye!\n");
            break;
        }

        if (query[0] == '\0') {
            printf("Please enter a name or ID.\n");
            continue;
        }

        int match_count = search_students(students, count, query, results);
        display_students(results, match_count);
    }

    return 0;
}
