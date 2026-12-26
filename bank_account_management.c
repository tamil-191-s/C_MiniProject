#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>

#define DATA_FILE "accounts.dat"
#define TEMP_FILE "accounts.tmp"
#define NAME_LEN 50
#define PHONE_LEN 16

typedef struct {
    long long accountNo;
    char name[NAME_LEN];
    char phone[PHONE_LEN];
    double balance;
} Account;

void showMenu(void);
int readLongLong(const char *prompt, long long *value);
int readAmount(const char *prompt, double *amount);
int readText(const char *prompt, char *text, size_t size);
int accountExists(long long accountNo);
void addAccount(void);
void displayAccounts(void);
void searchAccount(void);
void depositMoney(void);
void withdrawMoney(void);
void updateAccount(void);
void closeAccount(void);
void printAccount(const Account *account);

int main(void)
{
    long long choice;
    do {
        showMenu();
        if (!readLongLong("Enter your choice: ", &choice)) {
            printf("Invalid input. Enter a menu number.\n");
            continue;
        }
        switch (choice) {
            case 1: addAccount(); break;
            case 2: displayAccounts(); break;
            case 3: searchAccount(); break;
            case 4: depositMoney(); break;
            case 5: withdrawMoney(); break;
            case 6: updateAccount(); break;
            case 7: closeAccount(); break;
            case 8: printf("Thank you for using the system.\n"); break;
            default: printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 8);
    return 0;
}

void showMenu(void)
{
    printf("\n===== BANK ACCOUNT MANAGEMENT SYSTEM =====\n");
    printf("1. Create new account\n2. Display all accounts\n3. Search account\n");
    printf("4. Deposit money\n5. Withdraw money\n6. Update account details\n");
    printf("7. Close account\n8. Exit\n");
}

int readLongLong(const char *prompt, long long *value)
{
    char line[100], *end;
    long long result;
    printf("%s", prompt);
    if (!fgets(line, sizeof line, stdin)) return 0;
    errno = 0;
    result = strtoll(line, &end, 10);
    while (isspace((unsigned char)*end)) end++;
    if (end == line || *end != '\0' || errno == ERANGE) return 0;
    *value = result;
    return 1;
}

int readAmount(const char *prompt, double *amount)
{
    char line[100], *end;
    double result;
    printf("%s", prompt);
    if (!fgets(line, sizeof line, stdin)) return 0;
    errno = 0;
    result = strtod(line, &end);
    while (isspace((unsigned char)*end)) end++;
    if (end == line || *end != '\0' || errno == ERANGE || result <= 0.0) return 0;
    *amount = result;
    return 1;
}

int readText(const char *prompt, char *text, size_t size)
{
    size_t len;
    int ch;
    printf("%s", prompt);
    if (!fgets(text, (int)size, stdin)) return 0;
    len = strcspn(text, "\n");
    if (text[len] == '\n') text[len] = '\0';
    else while ((ch = getchar()) != '\n' && ch != EOF) { }
    return len > 0;
}

int accountExists(long long number)
{
    FILE *fp = fopen(DATA_FILE, "rb");
    Account a;
    if (!fp) return 0;
    while (fread(&a, sizeof a, 1, fp) == 1) {
        if (a.accountNo == number) { fclose(fp); return 1; }
    }
    fclose(fp);
    return 0;
}

void addAccount(void)
{
    Account a;
    FILE *fp;
    printf("\n--- CREATE NEW ACCOUNT ---\n");
    if (!readLongLong("Enter account number: ", &a.accountNo) || a.accountNo <= 0) {
        printf("Invalid account number. Use a positive whole number.\n"); return;
    }
    if (accountExists(a.accountNo)) { printf("Error: Account number already exists.\n"); return; }
    if (!readText("Enter account holder name: ", a.name, sizeof a.name) ||
        !readText("Enter phone number: ", a.phone, sizeof a.phone)) {
        printf("Invalid details. Fields cannot be empty.\n"); return;
    }
    a.balance = 0.0;
    fp = fopen(DATA_FILE, "ab");
    if (!fp) { printf("Error: Unable to open account file.\n"); return; }
    if (fwrite(&a, sizeof a, 1, fp) == 1) printf("Account created successfully.\n");
    else printf("Error: Account could not be saved.\n");
    fclose(fp);
}

void printAccount(const Account *a)
{
    printf("%-12lld %-22s %-16s %12.2f\n", a->accountNo, a->name, a->phone, a->balance);
}

void displayAccounts(void)
{
    FILE *fp = fopen(DATA_FILE, "rb");
    Account a; int count = 0;
    if (!fp) { printf("No account records found.\n"); return; }
    printf("\n%-12s %-22s %-16s %12s\n", "Account No.", "Holder Name", "Phone", "Balance");
    while (fread(&a, sizeof a, 1, fp) == 1) { printAccount(&a); count++; }
    fclose(fp); printf("Total accounts: %d\n", count);
}

void searchAccount(void)
{
    FILE *fp; Account a; long long number; int found = 0;
    if (!readLongLong("Enter account number to search: ", &number)) { printf("Invalid account number.\n"); return; }
    fp = fopen(DATA_FILE, "rb");
    if (!fp) { printf("No account records found.\n"); return; }
    while (fread(&a, sizeof a, 1, fp) == 1) if (a.accountNo == number) {
        printf("Account found:\nAccount number : %lld\nHolder name    : %s\nPhone number   : %s\nBalance        : %.2f\n", a.accountNo, a.name, a.phone, a.balance);
        found = 1; break;
    }
    fclose(fp); if (!found) printf("Account number %lld not found.\n", number);
}

void updateBalance(long long number, double amount, int deposit)
{
    FILE *fp = fopen(DATA_FILE, "r+b"); Account a; int found = 0;
    if (!fp) { printf("No account records found.\n"); return; }
    while (fread(&a, sizeof a, 1, fp) == 1) if (a.accountNo == number) {
        found = 1;
        if (!deposit && amount > a.balance) printf("Insufficient balance. Available balance: %.2f\n", a.balance);
        else {
            a.balance = deposit ? a.balance + amount : a.balance - amount;
            if (fseek(fp, -(long)sizeof a, SEEK_CUR) == 0 && fwrite(&a, sizeof a, 1, fp) == 1)
                printf("%s successful. Updated balance: %.2f\n", deposit ? "Deposit" : "Withdrawal", a.balance);
            else printf("Error: Could not update account file.\n");
        }
        break;
    }
    fclose(fp); if (!found) printf("Account number %lld not found.\n", number);
}

void depositMoney(void)
{
    long long n; double amount;
    if (!readLongLong("Enter account number: ", &n) || !readAmount("Enter deposit amount: ", &amount)) { printf("Invalid account number or amount.\n"); return; }
    updateBalance(n, amount, 1);
}

void withdrawMoney(void)
{
    long long n; double amount;
    if (!readLongLong("Enter account number: ", &n) || !readAmount("Enter withdrawal amount: ", &amount)) { printf("Invalid account number or amount.\n"); return; }
    updateBalance(n, amount, 0);
}

void updateAccount(void)
{
    FILE *fp = fopen(DATA_FILE, "r+b"); Account a; long long n; char name[NAME_LEN], phone[PHONE_LEN]; int found = 0;
    if (!readLongLong("Enter account number to update: ", &n)) { printf("Invalid account number.\n"); if (fp) fclose(fp); return; }
    if (!fp) { printf("No account records found.\n"); return; }
    while (fread(&a, sizeof a, 1, fp) == 1) if (a.accountNo == n) {
        found = 1;
        if (!readText("Enter new holder name: ", name, sizeof name) || !readText("Enter new phone number: ", phone, sizeof phone)) printf("Invalid details. Account was not changed.\n");
        else {
            strcpy(a.name, name); strcpy(a.phone, phone);
            if (fseek(fp, -(long)sizeof a, SEEK_CUR) == 0 && fwrite(&a, sizeof a, 1, fp) == 1) printf("Account details updated successfully.\n");
            else printf("Error: Could not update account file.\n");
        }
        break;
    }
    fclose(fp); if (!found) printf("Account number %lld not found.\n", n);
}

void closeAccount(void)
{
    FILE *src, *tmp; Account a; long long n; int found = 0, error = 0;
    if (!readLongLong("Enter account number to close: ", &n)) { printf("Invalid account number.\n"); return; }
    src = fopen(DATA_FILE, "rb"); if (!src) { printf("No account records found.\n"); return; }
    tmp = fopen(TEMP_FILE, "wb"); if (!tmp) { fclose(src); printf("Unable to create temporary file.\n"); return; }
    while (fread(&a, sizeof a, 1, src) == 1) {
        if (a.accountNo == n) { found = 1; continue; }
        if (fwrite(&a, sizeof a, 1, tmp) != 1) { error = 1; break; }
    }
    fclose(src); fclose(tmp);
    if (error || !found) { remove(TEMP_FILE); printf(error ? "Error writing temporary file.\n" : "Account not found.\n"); return; }
    if (remove(DATA_FILE) != 0 || rename(TEMP_FILE, DATA_FILE) != 0) printf("Error replacing account file.\n");
    else printf("Account closed successfully.\n");
}
