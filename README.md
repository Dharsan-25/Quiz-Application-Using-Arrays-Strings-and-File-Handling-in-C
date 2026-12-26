QuizMaster Pro
Quiz Application Using Arrays, Strings and File Handling in C | Project No. 15

QuizMaster Pro is an interactive C programming quiz application designed for students revising the six topics of 26GE005 – Problem Solving Using C. It contains 36 multiple-choice questions and helps students practise incorrect answers through a smart retry feature.
Project Details
Detail	Information
Institution	Bannari Amman Institute of Technology
Department	Electronics and Communication Engineering
Course	26GE005 – Problem Solving Using C
Project number	15
Academic year	2026–2027
Language	C (C11)
Features
- 36 questions covering six syllabus topics, with six questions per topic
- Automatic scoring and accuracy calculation
- Smart retry for missed questions
- Correct answers with explanations
- Personal score history and topic-wise high-score leader
- Score storage using file handling
- Menu-based navigation and input validation
- Single C source file with an integrated question bank
Syllabus Coverage
Module	Topics
Module 1	Problem solving and algorithms; C programming basics; control structures, arrays and strings
Module 2	Functions and modular programming; pointers and dynamic memory; structures, unions and file handling
The program uses arrays, strings, conditional statements, loops, functions, structures, pointers, dynamic memory allocation, enumerations and file handling. Recursion, unions and function pointers are also covered in the quiz questions.
How to Compile and Run
Download or clone this repository and open a terminal in the project folder. A C11-compatible compiler such as GCC is required.
Windows (PowerShell)
gcc -std=c11 -Wall -Wextra QuizMaster_Online.c -o quiz.exe
.\quiz.exe
Linux or macOS
gcc -std=c11 -Wall -Wextra QuizMaster_Online.c -o quiz
./quiz
Online compiler
1. Open an online C compiler with interactive standard input.
2. Paste or upload the complete QuizMaster_Online.c file.
3. Select C as the programming language and run the program.
4. Enter a one-word player name and choose a menu option.
No external question files are required. Online compilers may reset saved scores between sessions.
How to Use
Menu option	Action
1	Start a quiz
2	View personal score history
3	View the highest scorer for a selected topic
0	Exit
Choose a topic and enter A, B, C or D for each question. Each correct answer earns one mark. After the first round, the program saves the original score and offers another attempt at only the missed questions.

For example, a first score of 5/6 gives 83.3% accuracy. Correcting the missed question on retry leaves the saved first score unchanged.
Program Output
Main Menu and Topic Selection

Quiz Question

Score Calculation and Smart Retry

Answer Review

Personal Score History

Topic Leader

These images show rendered output from actual terminal runs of the program.
Testing
The program was compiled with GCC on Linux using -std=c11 -Wall -Wextra -Werror -pedantic. The following cases passed:
- Correct answers for all six topics
- Invalid menu and answer input
- Lowercase answer input
- Retry of incorrect answers
- Zero-score round
- Score history after restart
- Tied high scores
- Graceful handling of unavailable score storage
The Windows and macOS run commands are provided for convenience, but those platforms have not been tested.
File Storage
The program automatically creates scores.txt when a completed score can be saved. This file contains local practice data. Do not upload personal scores to a public repository.
Student Details
Detail	Information
Student Name	Dharsan
Roll Number	7376261EC161
Course Faculty	RAMYA R
Conclusion
QuizMaster Pro demonstrates how fundamental C programming concepts can be combined to build a useful learning application with interactive questions, score tracking and targeted revision.
