# Campus360 – University Management System

A console-based university management application written in **C++** for a first-semester programming portfolio.

Campus360 helps manage student records, course information, enrollments, and examination marks. It is intentionally built with beginner/intermediate procedural C++ concepts rather than external frameworks.

## Features

### Student management
- Register a student with a unique ID
- View all registered students
- Search by student ID
- Update student details
- Delete a student and their related enrollments

### Course management
- Add courses with unique course IDs
- View the course catalogue

### Enrollment and results
- Enroll a registered student in an existing course
- Prevent duplicate enrollments
- Enter or update marks out of 100
- Calculate a letter grade
- View an individual student's result report
- View all enrollments and marks

### Other features
- Dashboard counts
- Sort students by ID
- Save data to text files so records remain after closing the program
- Input validation for menu choices, IDs, semesters, credit hours, and marks

## Concepts demonstrated

- Variables, data types, operators, and input/output
- `if` statements and `switch`
- `for`, `while`, and `do-while` loops
- Functions and function parameters
- Structures
- Fixed-size arrays
- Searching and sorting (linear search and bubble sort)
- Strings and string manipulation
- Pointers and pointer member access
- File handling with `ifstream` and `ofstream`

> Note: The original course outline supplied for this project lists C topics, while the student confirmed that the language used was C++. This repository is implemented in C++ as requested. It uses structures and fixed-size arrays to keep the design close to introductory procedural programming.

## Download the project

You can either browse the source files directly on GitHub or download the complete project as a ZIP archive.

1. Download [`Campus360-University-Management.zip`](./Campus360-University-Management.zip) from this repository.
2. Extract the ZIP file on your computer.
3. Open the extracted `Campus360-University-Management` folder in Visual Studio Code or a terminal.
4. Open the terminal in the project root (the folder containing `src` and `data`).
5. Follow the compile and run instructions below for your operating system.

## Requirements

- A C++ compiler supporting C++17 (GCC, MinGW-w64, or Clang)
- Windows, macOS, or Linux

## Run on Windows

1. Install a C++ compiler. One option is MinGW-w64.
2. Open this project folder in Visual Studio Code, Code::Blocks, or a terminal.
3. Open a terminal in the project root (the folder containing `src` and `data`).
4. Compile:

   ```bash
   g++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp -o Campus360.exe
   ```

5. Run in PowerShell:

   ```powershell
   .\Campus360.exe
   ```

   Or in Command Prompt:

   ```cmd
   Campus360.exe
   ```

## Run on macOS / Linux

From the project root:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp -o Campus360
./Campus360
```

## Important: run from the project root

Campus360 stores data in the relative `data/` folder. Run the executable while your terminal's current directory is the project root so it can read and write:

- `data/students.txt`
- `data/courses.txt`
- `data/enrollments.txt`

The files are created/updated automatically when records are saved. The included files are initially empty.

## First-time test walkthrough

1. Run Campus360.
2. Choose `2` (Course Management), then `1` (Add course).
   - Example course ID: `101`
   - Course title: `Programming Fundamentals`
   - Credit hours: `3`
3. Return to the main menu and choose `1` (Student Management), then `1` (Register student).
   - Example student ID: `1001`
   - Name: `Ayesha Khan`
   - Department: `Software Engineering`
   - Semester: `1`
   - Email: `ayesha@example.com`
4. Choose `3` (Examination & Results), then `1` (Enroll student in a course).
   - Student ID: `1001`
   - Course ID: `101`
5. Choose `2` (Enter/update marks) and enter `87`.
6. Choose `3` (View a student's result report) and enter `1001`.
7. Exit using `0`. Run the program again and verify that the records remain.

The example data is for testing only. Do not use real personal student data in a public repository.

## Grade scale

| Marks | Grade |
|---:|:---|
| 90–100 | A |
| 80–89.99 | B |
| 70–79.99 | C |
| 60–69.99 | D |
| 0–59.99 | F |

This is a sample scale for the project, not an official university grading policy.

## Data format

The application uses simple pipe-separated text files. The `|` character typed inside a field is replaced with `/` to protect the file format.

## Current limitations

- Data is stored locally in text files, not in a database.
- The application is single-user and console-based.
- It uses fixed-size arrays (up to 500 students, 100 courses, and 2,000 enrollments).
- It does not include authentication or role-based permissions.
- It is an educational portfolio project, not production university software.

## Suggested future improvements

- Add authentication and admin/student roles
- Add course update and delete operations
- Add attendance management
- Add a database such as SQLite or PostgreSQL
- Add automated unit tests
- Build a graphical or web interface

## Repository structure

```text
Campus360-University-Management/
├── src/
│   └── main.cpp
├── data/
│   ├── students.txt
│   ├── courses.txt
│   └── enrollments.txt
├── docs/
│   └── PROJECT_DOCUMENTATION.md
├── screenshots/
├── .gitignore
├── README.md
└── LICENSE
```

## Author

Add your name and university details here before publishing, if you want them public.
