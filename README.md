# Student Data Processing Workflow (C)

This program follows the requested workflow:

1. **File handling / load data** from `students.txt`
2. **Validation + exception-style error handling** for missing/invalid data
3. **Sorting** student records with **Quick Sort** (by ID, ready to extend to GPA)
4. **Search / user query** by exact ID or partial name
5. **Display** matching student details

## Build

```bash
gcc -std=c11 -Wall -Wextra -pedantic student_processor.c -o student_processor
```

## Run

```bash
./student_processor
```

Type a student ID (e.g., `103`) or part of a name (e.g., `luan`).
Type `exit` to quit.
