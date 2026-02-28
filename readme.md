# Assignment 2 – Course Marks Data

**Student:** Jindong Wang  
**Student ID:** 11072535  
**Course:** PHYS30762 / 63762  
**Date:** 28/02/2026  

---

## Overview

This program reads a dataset of course marks from a file called `course_marks.dat` and performs basic statistical analysis.

Each line in the file contains:
- A mark (double)
- A course code (integer)
- A course title (string)

From a statistical point of view, the purpose of this program is to:

1. Load the dataset into memory.
2. Display the full list of observations.
3. Compute descriptive statistics:
   - Sample size (N)
   - Sample mean
   - Sample standard deviation (using N − 1)
   - Standard error of the mean
4. Allow the user to filter the data by academic year.
5. Optionally sort the filtered data (by course name or by score, ascending or descending).

The goal was to combine programming structure with statistical reasoning in a clear and reproducible way.

---

## Program Design

I structured the program with:

- A `struct` to represent each course record.
- A `std::vector` to store the dataset.
- Separate functions for:
  - Printing tables
  - Computing statistics
  - Validating user input
- Input validation loops to ensure the program does not skip questions when invalid data is entered.

I paid particular attention to:
- Correct statistical formulas.
- Clean input handling (`std::getline` instead of mixing `cin >>`).
- Preventing logical errors when users type invalid answers.

---

## How I Used AI During Development

I want to clearly explain how AI was used in this assignment.

### 1. Debugging Toolchain Issues

At one point, I encountered linker errors because I compiled the program using `gcc` instead of `g++`.  
I used AI to help diagnose why standard library symbols like `std::cout` were undefined.  
Through that process, I learned the difference between the C and C++ compilers and how linking works in C++.

### 2. Improving Input Validation

I initially struggled with input handling (especially when users typed invalid strings like random letters).  
I used AI to refine my validation logic so that:
- Invalid input does not skip questions.
- The program re-prompts the user properly.
- `std::getline` is used consistently to avoid leftover characters in the buffer.

I rewrote and tested the input loops myself to ensure I understood the logic.

### 3. Clarifying Statistical Comments

I used AI to help me write detailed comments explaining:
- The meaning of the sample mean.
- Why we divide by \( N - 1 \).
- The interpretation of standard error.
- The statistical purpose of each function.

However, the formulas themselves and the implementation were checked and understood by me.

### 4. Code Documentation

AI helped me expand my comments so that the code explains not only *what* it does, but also *why* it does it.  
I reviewed every comment and made sure I could explain the code without assistance.

---

## What AI Was NOT Used For

- AI did not automatically generate a final submission without review.
- I did not copy a complete solution without understanding it.
- I verified every statistical formula myself.
- I tested all input cases manually.

I treated AI as:
- A debugging assistant,
- A code explanation tool,
- And a productivity aid for writing documentation.

Similar to how one might consult documentation, Stack Overflow, or ask a teaching assistant.

---

## What I Learned

Through this assignment, I improved my understanding of:

- File input/output in C++
- Vector-based data storage
- Descriptive statistical computation
- Input validation logic
- Sorting with `std::sort`
- The importance of Bessel’s correction
- The role of standard error in inference
- The C++ compilation and linking process

Most importantly, I learned how programming supports statistical analysis in a structured way.

---

## Possible Improvements

If extended further, this program could include:

- Ranking numbers when sorting by score.
- Exporting results to CSV.
- Allowing multiple-year selection.
- Visualising mark distributions.
- Adding confidence intervals for the mean.

---

## Final Statement

I confirm that I understand the code submitted and the statistical methods implemented.  
AI was used responsibly as a support tool, and I ensured that I fully understand the final program.