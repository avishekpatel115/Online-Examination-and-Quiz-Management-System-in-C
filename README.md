# Online-Examination-and-Quiz-Management-System-in-C
# Online Examination and Quiz Management System

## 1. Problem Statement

Traditional examination systems involve manual question preparation, answer collection, evaluation and result calculation. These processes can be time-consuming and may lead to errors.

The **Online Examination and Quiz Management System** aims to simplify the examination process using the C programming language. It allows administrators to add questions, students to attend examinations, and the system to automatically evaluate answers and generate performance reports.

## 2. Features

- **Admin Login:** Provides password-protected access to the administrator panel.
- **Question Management:** Administrators can add and view multiple-choice and True/False questions.
- **Student Examination:** Students can enter their name and roll number and attend the available examination.
- **Automatic Evaluation:** Automatically checks submitted answers against the correct answers.
- **Score Calculation:** Calculates total marks and percentage.
- **Grade Generation:** Assigns grades based on student performance.
- **Result Management:** Displays examination results and previous performance reports.
- **File Handling:** Stores questions, student responses and examination results for future access.

## 3. Technologies Used

- **Language:** C Programming
- **Compiler:** GCC
- **IDE:** Dev-C++ / Code::Blocks / VS Code
- **Storage:** File Handling

## 4. C Programming Concepts Implemented

| Concept | Purpose |
|---|---|
| Arrays | Store questions, options and answers. |
| Functions | Perform different examination operations. |
| Pointers | Pass arrays to functions. |
| Structures | Store student, question and result information. |
| Union | Store different answer formats. |
| File Pointers | Save and retrieve examination data. |
| Storage Classes | Implement static, register, auto and extern. |

## 5. How the System Works

1. The administrator logs in using the admin password.
2. The administrator adds questions to the question bank.
3. Students enter their details to start the examination.
4. The system displays questions and collects answers.
5. Submitted answers are automatically evaluated.
6. The system calculates marks and percentages.
7. The final result is displayed and saved.
8. Previous examination results can be viewed through the main menu.

## 6. How to Compile and Run

**Requirements:** GCC compiler or any C programming IDE.

**Step 1:** Save the C source code as `quiz_system.c`.

**Step 2:** Open the terminal in the folder containing the source code.

**Step 3:** Compile the program using GCC:

```bash
gcc quiz_system.c -o quiz_system
```

**Step 4:** Run the program.

For Windows:

```bash
quiz_system.exe
```

For Linux:

```bash
./quiz_system
```

**Admin Password:** `admin123`

## 7. Future Improvements

- Add student login authentication.
- Introduce an examination timer.
- Add question editing and deletion.
- Support subject-wise examinations.
- Implement random question selection.
- Generate more detailed student performance reports.

## 8. Conclusion

The Online Examination and Quiz Management System demonstrates how C programming can be used to simplify and automate the examination process. It reduces manual work through automatic evaluation, score calculation and result generation.

This project also provides practical experience in implementing important C concepts such as arrays, functions, pointers, structures, unions, file handling and storage classes.

---

**Developed as an Academic C Programming Project.**
