# Student Record Management System

C Programming micro project, Semester I (2026–27), VESIT, Department of Computer Engineering.

A menu-driven C program that stores students' marks and attendance, calculates their percentage and result, and saves everything in a file. There is also a website version with the same logic.

## Features

- Add, display, search, update and delete students
- Marks in 3 subjects (Maths, Physics, C Programming), checked to be between 0 and 100
- Percentage and result worked out automatically:
  - FAIL if any subject is below 40
  - Distinction (75%+), First Class (60%+), Second Class (50%+), Pass Class
- Attendance: lectures held and lectures attended; below 75% is a **Defaulter**
- Class report: average, passed, failed, topper and list of defaulters
- Wrong input (letters, marks like 105, repeated roll numbers) is rejected
- Data is saved in `students.txt` and loaded again the next time

## How to run

**C program**

```
gcc student_management.c -o student_management
./student_management
```

Or open `student_management.c` in Code::Blocks and press F9.

**Website**

Open `web/index.html` in any browser. Click "Load sample data" to try it.

## Screenshots

| C program | Website |
|---|---|
| ![Display](screenshots/S5_display.png) | ![Dashboard](screenshots/W1_dashboard.png) |
| ![Class report](screenshots/S7_report.png) | ![Attendance](screenshots/W7_attendance.png) |

## Concepts used

Arrays, loops, if-else, switch-case, functions and file handling (`fopen`, `fprintf`, `fscanf`). The website uses HTML, CSS and JavaScript.

## Files

- `student_management.c` – the C program
- `web/index.html` – the website
- `docs/Report.pdf` – project report
- `docs/Presentation.pdf` – presentation slides

## Team (Div D2A, Group 7, Batch 2)

- Nihal Singh (56)
- Akshita Singh (54)
- Arav Rawlani (50)

Project mentor: Nusrat Ansari
