# Restoring and Non-Restoring Division Simulator

A step-by-step C simulator demonstrating **unsigned binary division** using the **Restoring** and **Non-Restoring Division Algorithms** at the register-transfer level (RTL).

## Project Information
- **University:** Green University of Bangladesh
- **Department:** Computer Science and Engineering
- **Course:** Computer Architecture (CSE211)
- **Section:** 242 D4
- **Team Serial:** Team10
- **Submitted By:** Usshas Sarker Antor (Student ID: 213002121)
- **Submitted To:** Md. Sabbir Hosen Mamun, Lecturer, GUB
- **Submission Date:** 23-12-2026

## Features
- Simulates both **Restoring Division** and **Non-Restoring Division** side by side.
- Displays full register trace tables (`A`, `Q`, `M`, sign bit `MSB`, and `Q0` updates).
- Includes a built-in **Demo Mode** (`7 / 3`, 4-bit) matching the project report and slides.
- Supports **Custom Input** with automatic bit-width detection (minimum 4-bit, customizable up to 16-bit).
- Offers **Step-by-Step Pause Mode** for live classroom presentations.
- Counts total **Subtractions** and **Additions** to compare algorithm efficiency.

## Project Structure
```text
Team10-CSE211-242D4-ProjectCodebase/
├── division_simulator.c
├── README.md
└── .gitignore
```

## How to Compile and Run

### Using GCC (Terminal / Command Prompt)
```bash
gcc division_simulator.c -o division_simulator
./division_simulator
```

### Using Code::Blocks
1. Open `division_simulator.c` in Code::Blocks.
2. Press **F9** (Build and Run).

## Sample Output (`7 / 3`, 4-bit)
- **Restoring Division:** Quotient `Q = 2 (0010)`, Remainder `A = 1 (00001)` | Subtractions: `4`, Additions (Restores): `3`, Total: `7`
- **Non-Restoring Division:** Quotient `Q = 2 (0010)`, Remainder `A = 1 (00001)` | Subtractions: `2`, Additions: `3`, Total: `5`

## License
Academic coursework project for CSE211, Green University of Bangladesh.
