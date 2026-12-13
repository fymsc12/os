# CS504 – Advanced Operating System (AOS) Practical Solutions

This repository contains C solutions for all 25 slips in the supplied PDF. Each slip has `Q1.c` and `Q2.c`, plus a short README with a simple-English explanation and compile/run instructions.

## Requirements
- Linux (Ubuntu/Debian or another POSIX-like system)
- GCC compiler

Install GCC on Ubuntu:
```bash
sudo apt update
sudo apt install build-essential
```

## Compile and run
Go to a slip folder, then compile the required question:
```bash
cd Slip-01
gcc Q1.c -o q1
./q1
```
Some programs require command-line arguments. Read the corresponding `Q1-README.md` or `Q2-README.md`.

## Important notes
- The source PDF has 25 pages; folders `Slip-01` to `Slip-25` follow that page order.
- Some questions repeat across slips. The code is included in each relevant slip folder so each slip is self-contained.
- These are educational lab solutions. Test signal and process programs in a Linux terminal.
- `run_command_timeout` is a basic demonstration of `fork`, `exec`, alarms and child completion; for strict timeout enforcement, the parent should kill the child when the alarm expires.
- `wait4()` is a Linux interface used for child resource usage, so compile that example on Linux.

## Upload to GitHub
Create a new GitHub repository named `CS504-Advanced-Operating-System`, then run:
```bash
git init
git add .
git commit -m "Add all 25 AOS slip solutions"
git branch -M main
git remote add origin https://github.com/YOUR-USERNAME/CS504-Advanced-Operating-System.git
git push -u origin main
```
Replace `YOUR-USERNAME` with your GitHub username.
