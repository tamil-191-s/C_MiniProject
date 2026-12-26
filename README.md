# Bank Account Management System in C

**Team 14 | 26GE005 – Problem Solving Using C**

A menu-driven C application that manages bank account records using structures and binary file handling.

## Team Members

|    Name     | Register Number |
|-------------|-----------------|
|  TAMIL S    | 7376262AD412    |
| SUDHARSAN M | 7376262AD403    |
| VENGADESH D | 7376262AD426    |

## Features

- Create new bank accounts
- Display all account records
- Search for an account using its account number
- Deposit money
- Withdraw money
- Update account-holder details
- Close an account
- Prevent duplicate account numbers
- Validate account numbers and transaction amounts
- Prevent withdrawals exceeding the available balance
- Store account records permanently using binary file handling

## Technologies Used

- Programming Language: C
- Compiler: GCC
- Concepts: Structures, Functions, Pointers, Loops, Decision Making and File Handling
- Version Control: Git and GitHub

## How to Compile and Run

### Windows

```powershell
gcc bank_account_management.c -o bank_account_management.exe
.\bank_account_management.exe
```

### Linux / macOS

```bash
gcc bank_account_management.c -o bank_account_management
./bank_account_management
```

## Sample Outputs

Screenshots of the program execution are available in the `sample_outputs` folder.

1. Creating, displaying and searching an account.
2. Depositing and withdrawing money.
3. Displaying the updated account balance.

## File Storage

The program automatically creates an `accounts.dat` file to store account records. The file is generated when the program runs and is not included in the repository.

## Project Disclaimer

This project is developed for academic learning purposes. It is not connected to a real banking system and should not be used to store actual customer or financial information.