# CodeAlpha__Bank.management
Bank Account Management System <br>
A console banking application in C, built as Internship Task 4 (High-Banking System mini project).

## Features
- Create an account
- Deposit and withdraw money
- Balance enquiry
- Input validation and overdraft protection
- Data is saved to `accounts.dat`, so it persists between runs

## Concepts used
- **Structures:** each account is an `Account` record
- **Functions:** one for each operation
- **File handling:** binary records read and updated with `fread`, `fwrite` and `fseek`

## Run
```bash
gcc -std=c99 -Wall -Wextra bank.c -o bank
./bank          # Windows: bank.exe
```

## Limitations
A learning project: no login or encryption, and the data file is not portable across different systems.
