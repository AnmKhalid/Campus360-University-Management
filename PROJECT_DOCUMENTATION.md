# Campus360 Project Documentation

## 1. Project overview
Campus360 is a console-based university management system implemented in C++. It manages student profiles, course records, student-course enrollments, and examination marks.

## 2. Problem statement
Small academic record workflows can involve repeated manual entry and searching. Campus360 demonstrates how a simple program can organize core student and course records and preserve them between program sessions.

## 3. Objectives
- Register, view, search, update, and delete student records.
- Maintain a simple course catalogue.
- Enroll students in courses.
- Record marks and calculate a sample letter grade.
- Save and reload records using text files.
- Practice procedural programming concepts.

## 4. Scope
Included: student management, course creation/listing, enrollment, marks, result reports, dashboard counts, and sorting students by ID.

Not included: authentication, attendance, fees, timetable management, network access, or database integration.

## 5. Data design
- Student: ID, name, department, semester, email.
- Course: ID, title, credit hours.
- Enrollment: student ID, course ID, marks, and whether marks have been entered.

The program uses fixed-size arrays of structures. Text files in `data/` persist each collection.

## 6. Main algorithms
- Linear search: locate a student or course by ID.
- Duplicate validation: check IDs and student-course enrollment pairs before insertion.
- Bubble sort: sort student records by ID.
- Grade calculation: map marks to a sample grade scale using conditional statements.

## 7. Testing checklist
- [ ] Add a student with a new ID.
- [ ] Attempt to add a duplicate student ID.
- [ ] Search for an existing and a missing student.
- [ ] Update student details.
- [ ] Delete a student and verify their enrollments are removed.
- [ ] Add a course and attempt a duplicate course ID.
- [ ] Enroll a student in a course.
- [ ] Attempt a duplicate enrollment.
- [ ] Enter marks at grade boundaries (59, 60, 70, 80, 90, 100).
- [ ] View a student's result report.
- [ ] Exit and restart; confirm records persist.
- [ ] Sort students by ID.

## 8. Known limitations
This is an educational single-user console application. It uses local plain-text files and fixed-size arrays. It is not intended for production use or real confidential student records.
