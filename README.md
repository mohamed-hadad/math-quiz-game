# 🧮 Math Quiz Game

An interactive, educational console application developed in C++. The game generates random math questions based on user-selected difficulty levels and mathematical operations, providing real-time feedback and detailed performance tracking.

## ✨ Features
* **Customizable Quizzes:** Choose the number of questions (up to 10 per game).
* **Multiple Difficulty Levels:** Supports `Easy` (single digits), `Medium` (double digits), `Hard` (advanced ranges), and `Mix` (randomized difficulty).
* **Diverse Operations:** Test your skills in `Addition`, `Subtraction`, `Multiplication`, `Division`, or a `Mix` of all four.
* **Interactive Visual Feedback:** The console background dynamically turns **Green** for correct answers and **Red** (with an audio alert) for incorrect ones.
* **Comprehensive Performance Report:** Displays total questions, difficulty level, operation type, and final pass/fail status with score breakdown.
* **Replay Functionality:** Seamlessly play multiple rounds without restarting the application.

## 🛠️ Concepts Applied
* Complex Object Arrays (storing custom structs inside arrays `stQuestionInfo QuesList[100]`).
* Pass-by-Reference (`stQuizInfo& Quiz`) for memory efficiency and state updating.
* Enumerations (`enum`) and Structures (`struct`) for robust data modeling.
* Conditional flow control and modular programming.

## 🚀 How to Run
1. Clone the repository.
2. Open the solution file `MathQuizGame.slnx` in Visual Studio.
3. Build and run the project (`Ctrl + F5`).