#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <string>
#include <limits>
#include <algorithm>

using namespace std;

// Campus360: beginner-friendly console University Management System.
// Uses fixed-size arrays, structures, functions, loops, conditions, searching,
// sorting, pointers (for swapping records), and text-file persistence.

const int MAX_STUDENTS = 500;
const int MAX_COURSES = 100;
const int MAX_ENROLLMENTS = 2000;

struct Student {
    int id;
    string name;
    string department;
    int semester;
    string email;
};

struct Course {
    int id;
    string title;
    int creditHours;
};

struct Enrollment {
    int studentId;
    int courseId;
    double marks;
    bool marksEntered;
};

Student students[MAX_STUDENTS];
Course courses[MAX_COURSES];
Enrollment enrollments[MAX_ENROLLMENTS];

int studentCount = 0;
int courseCount = 0;
int enrollmentCount = 0;

const string STUDENT_FILE = "data/students.txt";
const string COURSE_FILE = "data/courses.txt";
const string ENROLLMENT_FILE = "data/enrollments.txt";

string readLine(const string& prompt) {
    string value;
    cout << prompt;
    getline(cin, value);
    return value;
}

int readInt(const string& prompt, int minValue, int maxValue) {
    while (true) {
        cout << prompt;
        string line;
        getline(cin, line);
        stringstream ss(line);
        int value;
        char extra;
        if (ss >> value && !(ss >> extra) && value >= minValue && value <= maxValue)
            return value;
        cout << "Invalid input. Enter a number from " << minValue
             << " to " << maxValue << ".\n";
    }
}

double readDouble(const string& prompt, double minValue, double maxValue) {
    while (true) {
        cout << prompt;
        string line;
        getline(cin, line);
        stringstream ss(line);
        double value;
        char extra;
        if (ss >> value && !(ss >> extra) && value >= minValue && value <= maxValue)
            return value;
        cout << "Invalid input. Enter a value from " << minValue
             << " to " << maxValue << ".\n";
    }
}

string cleanField(string value) {
    // The | character separates fields in our simple text-file format.
    replace(value.begin(), value.end(), '|', '/');
    return value;
}

int findStudentIndex(int id) {
    for (int i = 0; i < studentCount; i++) {
        if (students[i].id == id) return i;
    }
    return -1;
}

int findCourseIndex(int id) {
    for (int i = 0; i < courseCount; i++) {
        if (courses[i].id == id) return i;
    }
    return -1;
}

int findEnrollmentIndex(int studentId, int courseId) {
    for (int i = 0; i < enrollmentCount; i++) {
        if (enrollments[i].studentId == studentId &&
            enrollments[i].courseId == courseId) return i;
    }
    return -1;
}

void saveStudents() {
    ofstream out(STUDENT_FILE);
    for (int i = 0; i < studentCount; i++) {
        out << students[i].id << '|'
            << cleanField(students[i].name) << '|'
            << cleanField(students[i].department) << '|'
            << students[i].semester << '|'
            << cleanField(students[i].email) << '\n';
    }
}

void saveCourses() {
    ofstream out(COURSE_FILE);
    for (int i = 0; i < courseCount; i++) {
        out << courses[i].id << '|'
            << cleanField(courses[i].title) << '|'
            << courses[i].creditHours << '\n';
    }
}

void saveEnrollments() {
    ofstream out(ENROLLMENT_FILE);
    for (int i = 0; i < enrollmentCount; i++) {
        out << enrollments[i].studentId << '|'
            << enrollments[i].courseId << '|'
            << enrollments[i].marks << '|'
            << (enrollments[i].marksEntered ? 1 : 0) << '\n';
    }
}

void loadStudents() {
    ifstream in(STUDENT_FILE);
    string line;
    while (getline(in, line) && studentCount < MAX_STUDENTS) {
        stringstream ss(line);
        string id, name, department, semester, email;
        if (getline(ss, id, '|') && getline(ss, name, '|') &&
            getline(ss, department, '|') && getline(ss, semester, '|') &&
            getline(ss, email)) {
            try {
                students[studentCount++] = {stoi(id), name, department,
                                            stoi(semester), email};
            } catch (...) {
                // Ignore malformed rows rather than stopping the application.
            }
        }
    }
}

void loadCourses() {
    ifstream in(COURSE_FILE);
    string line;
    while (getline(in, line) && courseCount < MAX_COURSES) {
        stringstream ss(line);
        string id, title, credits;
        if (getline(ss, id, '|') && getline(ss, title, '|') &&
            getline(ss, credits)) {
            try {
                courses[courseCount++] = {stoi(id), title, stoi(credits)};
            } catch (...) {}
        }
    }
}

void loadEnrollments() {
    ifstream in(ENROLLMENT_FILE);
    string line;
    while (getline(in, line) && enrollmentCount < MAX_ENROLLMENTS) {
        stringstream ss(line);
        string studentId, courseId, marks, entered;
        if (getline(ss, studentId, '|') && getline(ss, courseId, '|') &&
            getline(ss, marks, '|') && getline(ss, entered)) {
            try {
                enrollments[enrollmentCount++] = {
                    stoi(studentId), stoi(courseId), stod(marks), stoi(entered) == 1
                };
            } catch (...) {}
        }
    }
}

void loadAllData() {
    loadStudents();
    loadCourses();
    loadEnrollments();
}

void pauseScreen() {
    cout << "\nPress Enter to continue...";
    string ignored;
    getline(cin, ignored);
}

void printStudent(const Student& s) {
    cout << left << setw(8) << s.id
         << setw(24) << s.name.substr(0, 22)
         << setw(20) << s.department.substr(0, 18)
         << setw(10) << s.semester
         << s.email << '\n';
}

void addStudent() {
    if (studentCount >= MAX_STUDENTS) {
        cout << "Student storage is full.\n";
        return;
    }

    int id = readInt("Enter student ID (1-999999): ", 1, 999999);
    if (findStudentIndex(id) != -1) {
        cout << "That student ID already exists.\n";
        return;
    }

    Student s;
    s.id = id;
    s.name = cleanField(readLine("Enter full name: "));
    s.department = cleanField(readLine("Enter department: "));
    s.semester = readInt("Enter current semester (1-12): ", 1, 12);
    s.email = cleanField(readLine("Enter email: "));

    if (s.name.empty() || s.department.empty()) {
        cout << "Name and department cannot be empty. Student not added.\n";
        return;
    }

    students[studentCount++] = s;
    saveStudents();
    cout << "Student registered successfully.\n";
}

void listStudents() {
    if (studentCount == 0) {
        cout << "No students registered yet.\n";
        return;
    }
    cout << "\n" << left << setw(8) << "ID" << setw(24) << "NAME"
         << setw(20) << "DEPARTMENT" << setw(10) << "SEMESTER"
         << "EMAIL\n";
    cout << string(85, '-') << '\n';
    for (int i = 0; i < studentCount; i++) printStudent(students[i]);
}

void searchStudent() {
    int id = readInt("Enter student ID to search: ", 1, 999999);
    int index = findStudentIndex(id);
    if (index == -1) {
        cout << "Student not found.\n";
        return;
    }
    cout << "\nStudent found:\n";
    printStudent(students[index]);
}

void updateStudent() {
    int id = readInt("Enter student ID to update: ", 1, 999999);
    int index = findStudentIndex(id);
    if (index == -1) {
        cout << "Student not found.\n";
        return;
    }

    cout << "Leave a field blank to keep its current value.\n";
    string value = readLine("Name [" + students[index].name + "]: ");
    if (!value.empty()) students[index].name = cleanField(value);

    value = readLine("Department [" + students[index].department + "]: ");
    if (!value.empty()) students[index].department = cleanField(value);

    value = readLine("Semester [" + to_string(students[index].semester) + "]: ");
    if (!value.empty()) {
        stringstream ss(value);
        int semester;
        char extra;
        if (ss >> semester && !(ss >> extra) && semester >= 1 && semester <= 12)
            students[index].semester = semester;
        else
            cout << "Invalid semester; keeping previous value.\n";
    }

    value = readLine("Email [" + students[index].email + "]: ");
    if (!value.empty()) students[index].email = cleanField(value);

    saveStudents();
    cout << "Student updated successfully.\n";
}

void deleteStudent() {
    int id = readInt("Enter student ID to delete: ", 1, 999999);
    int index = findStudentIndex(id);
    if (index == -1) {
        cout << "Student not found.\n";
        return;
    }

    string confirm = readLine("Delete this student and their enrollments? (y/n): ");
    if (confirm != "y" && confirm != "Y") {
        cout << "Deletion cancelled.\n";
        return;
    }

    for (int i = index; i < studentCount - 1; i++) students[i] = students[i + 1];
    studentCount--;

    // Remove related enrollments by shifting the remaining array elements.
    for (int i = 0; i < enrollmentCount; ) {
        if (enrollments[i].studentId == id) {
            for (int j = i; j < enrollmentCount - 1; j++)
                enrollments[j] = enrollments[j + 1];
            enrollmentCount--;
        } else {
            i++;
        }
    }

    saveStudents();
    saveEnrollments();
    cout << "Student and related enrollments deleted.\n";
}

void studentMenu() {
    int choice;
    do {
        cout << "\n--- STUDENT MANAGEMENT ---\n"
             << "1. Register student\n"
             << "2. View all students\n"
             << "3. Search student\n"
             << "4. Update student\n"
             << "5. Delete student\n"
             << "0. Back to main menu\n";
        choice = readInt("Choose: ", 0, 5);
        switch (choice) {
            case 1: addStudent(); break;
            case 2: listStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
        }
        if (choice != 0) pauseScreen();
    } while (choice != 0);
}

void addCourse() {
    if (courseCount >= MAX_COURSES) {
        cout << "Course storage is full.\n";
        return;
    }
    int id = readInt("Enter course ID (1-99999): ", 1, 99999);
    if (findCourseIndex(id) != -1) {
        cout << "That course ID already exists.\n";
        return;
    }
    string title = cleanField(readLine("Enter course title: "));
    int credits = readInt("Enter credit hours (1-6): ", 1, 6);
    if (title.empty()) {
        cout << "Course title cannot be empty.\n";
        return;
    }
    courses[courseCount++] = {id, title, credits};
    saveCourses();
    cout << "Course added successfully.\n";
}

void listCourses() {
    if (courseCount == 0) {
        cout << "No courses available.\n";
        return;
    }
    cout << "\n" << left << setw(12) << "COURSE ID"
         << setw(35) << "COURSE TITLE" << "CREDIT HOURS\n";
    cout << string(60, '-') << '\n';
    for (int i = 0; i < courseCount; i++) {
        cout << left << setw(12) << courses[i].id
             << setw(35) << courses[i].title
             << courses[i].creditHours << '\n';
    }
}

void courseMenu() {
    int choice;
    do {
        cout << "\n--- COURSE MANAGEMENT ---\n"
             << "1. Add course\n"
             << "2. View all courses\n"
             << "0. Back to main menu\n";
        choice = readInt("Choose: ", 0, 2);
        if (choice == 1) addCourse();
        else if (choice == 2) listCourses();
        if (choice != 0) pauseScreen();
    } while (choice != 0);
}

void enrollStudent() {
    int studentId = readInt("Enter student ID: ", 1, 999999);
    int courseId = readInt("Enter course ID: ", 1, 99999);

    if (findStudentIndex(studentId) == -1) {
        cout << "Student ID does not exist.\n";
        return;
    }
    if (findCourseIndex(courseId) == -1) {
        cout << "Course ID does not exist.\n";
        return;
    }
    if (findEnrollmentIndex(studentId, courseId) != -1) {
        cout << "Student is already enrolled in this course.\n";
        return;
    }
    if (enrollmentCount >= MAX_ENROLLMENTS) {
        cout << "Enrollment storage is full.\n";
        return;
    }

    enrollments[enrollmentCount++] = {studentId, courseId, 0.0, false};
    saveEnrollments();
    cout << "Student enrolled successfully.\n";
}

string gradeFromMarks(double marks) {
    if (marks >= 90) return "A";
    if (marks >= 80) return "B";
    if (marks >= 70) return "C";
    if (marks >= 60) return "D";
    return "F";
}

void enterMarks() {
    int studentId = readInt("Enter student ID: ", 1, 999999);
    int courseId = readInt("Enter course ID: ", 1, 99999);
    int index = findEnrollmentIndex(studentId, courseId);
    if (index == -1) {
        cout << "No matching enrollment found. Enroll the student first.\n";
        return;
    }

    double marks = readDouble("Enter marks out of 100: ", 0, 100);
    enrollments[index].marks = marks;
    enrollments[index].marksEntered = true;
    saveEnrollments();
    cout << "Marks saved. Grade: " << gradeFromMarks(marks) << '\n';
}

void studentResultReport() {
    int studentId = readInt("Enter student ID: ", 1, 999999);
    int sIndex = findStudentIndex(studentId);
    if (sIndex == -1) {
        cout << "Student not found.\n";
        return;
    }

    cout << "\nRESULT REPORT: " << students[sIndex].name
         << " (ID: " << studentId << ")\n";
    cout << left << setw(12) << "COURSE ID" << setw(30) << "COURSE"
         << setw(12) << "MARKS" << "GRADE\n";
    cout << string(65, '-') << '\n';

    bool found = false;
    for (int i = 0; i < enrollmentCount; i++) {
        if (enrollments[i].studentId == studentId) {
            found = true;
            int cIndex = findCourseIndex(enrollments[i].courseId);
            string courseName = (cIndex == -1) ? "Unknown course" : courses[cIndex].title;
            cout << left << setw(12) << enrollments[i].courseId
                 << setw(30) << courseName.substr(0, 28);
            if (enrollments[i].marksEntered) {
                cout << setw(12) << fixed << setprecision(2) << enrollments[i].marks
                     << gradeFromMarks(enrollments[i].marks) << '\n';
            } else {
                cout << setw(12) << "Pending" << "-\n";
            }
        }
    }
    if (!found) cout << "No course enrollments found for this student.\n";
}

void listEnrollments() {
    if (enrollmentCount == 0) {
        cout << "No enrollments recorded.\n";
        return;
    }
    cout << "\n" << left << setw(12) << "STUDENT ID"
         << setw(12) << "COURSE ID" << setw(12) << "MARKS" << "GRADE\n";
    cout << string(48, '-') << '\n';
    for (int i = 0; i < enrollmentCount; i++) {
        cout << left << setw(12) << enrollments[i].studentId
             << setw(12) << enrollments[i].courseId;
        if (enrollments[i].marksEntered) {
            cout << setw(12) << fixed << setprecision(2) << enrollments[i].marks
                 << gradeFromMarks(enrollments[i].marks) << '\n';
        } else {
            cout << setw(12) << "Pending" << "-\n";
        }
    }
}

void sortStudentsById() {
    // Bubble sort; pointer variables demonstrate address-based record swapping.
    for (int i = 0; i < studentCount - 1; i++) {
        for (int j = 0; j < studentCount - i - 1; j++) {
            Student* leftStudent = &students[j];
            Student* rightStudent = &students[j + 1];
            if (leftStudent->id > rightStudent->id) {
                Student temp = *leftStudent;
                *leftStudent = *rightStudent;
                *rightStudent = temp;
            }
        }
    }
    saveStudents();
    cout << "Students sorted by ID.\n";
    listStudents();
}

void reportsMenu() {
    int choice;
    do {
        cout << "\n--- EXAMINATION & RESULTS ---\n"
             << "1. Enroll student in a course\n"
             << "2. Enter/update marks\n"
             << "3. View a student's result report\n"
             << "4. View all enrollments and marks\n"
             << "0. Back to main menu\n";
        choice = readInt("Choose: ", 0, 4);
        switch (choice) {
            case 1: enrollStudent(); break;
            case 2: enterMarks(); break;
            case 3: studentResultReport(); break;
            case 4: listEnrollments(); break;
        }
        if (choice != 0) pauseScreen();
    } while (choice != 0);
}

void showDashboard() {
    cout << "\n========== CAMPUS360 OVERVIEW ==========\n"
         << "Registered students : " << studentCount << '\n'
         << "Available courses   : " << courseCount << '\n'
         << "Course enrollments  : " << enrollmentCount << '\n'
         << "========================================\n";
}

int main() {
    loadAllData();

    int choice;
    do {
        cout << "\n============================================\n"
             << "              CAMPUS360                     \n"
             << "       UNIVERSITY MANAGEMENT SYSTEM         \n"
             << "============================================\n"
             << "1. Student Management\n"
             << "2. Course Management\n"
             << "3. Examination & Results\n"
             << "4. Sort students by ID\n"
             << "5. Dashboard overview\n"
             << "0. Save and Exit\n"
             << "============================================\n";

        choice = readInt("Enter your choice: ", 0, 5);
        switch (choice) {
            case 1: studentMenu(); break;
            case 2: courseMenu(); break;
            case 3: reportsMenu(); break;
            case 4: sortStudentsById(); pauseScreen(); break;
            case 5: showDashboard(); pauseScreen(); break;
            case 0:
                saveStudents();
                saveCourses();
                saveEnrollments();
                cout << "All records saved. Thank you for using Campus360!\n";
                break;
        }
    } while (choice != 0);

    return 0;
}
