/* Bank Account Management System */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DATA_FILE "accounts.dat"
#define NAME_LEN 50
#define MAX_AMOUNT 10000000.0   /* per transaction, in rupees */

typedef struct {
    int number;
    char name[NAME_LEN];
    long long balance;          /* in paise, to avoid rounding errors */
} Account;

/* Reads one line and discards any extra characters. Exits on end of input. */
static void readLine(const char *prompt, char *buf, int size)
{
    printf("%s", prompt);
    fflush(stdout);
    if (!fgets(buf, size, stdin)) {
        printf("\nGoodbye!\n");
        exit(0);
    }
    if (!strchr(buf, '\n')) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF)
            ;
    }
    buf[strcspn(buf, "\n")] = '\0';
}

/* Returns a positive whole number, or -1 if invalid. */
static int readNumber(const char *prompt)
{
    char buf[32], *end;
    readLine(prompt, buf, sizeof buf);
    long n = strtol(buf, &end, 10);
    if (end == buf || *end != '\0' || n <= 0 || n > 999999999)
        return -1;
    return (int)n;
}

/* Returns the amount in paise, or -1 if invalid. */
static long long readAmount(const char *prompt)
{
    char buf[32], *end;
    readLine(prompt, buf, sizeof buf);
    double v = strtod(buf, &end);
    if (end == buf || *end != '\0' || !(v >= 0.01 && v <= MAX_AMOUNT))
        return -1;
    return (long long)(v * 100 + 0.5);
}

static void printBalance(long long paise)
{
    printf("Balance: Rs. %lld.%02lld\n", paise / 100, paise % 100);
}

/* Finds an account. Returns 1 and its position in the file if found. */
static int findAccount(int number, Account *acc, long *pos)
{
    FILE *fp = fopen(DATA_FILE, "rb");
    if (!fp)
        return 0;
    long at = 0;
    while (fread(acc, sizeof *acc, 1, fp) == 1) {
        if (acc->number == number) {
            if (pos)
                *pos = at;
            fclose(fp);
            return 1;
        }
        at = ftell(fp);
    }
    fclose(fp);
    return 0;
}

static int updateAccount(const Account *acc, long pos)
{
    FILE *fp = fopen(DATA_FILE, "r+b");
    if (!fp)
        return 0;
    int ok = fseek(fp, pos, SEEK_SET) == 0 &&
             fwrite(acc, sizeof *acc, 1, fp) == 1;
    if (fclose(fp) != 0)
        ok = 0;
    return ok;
}

static void createAccount(void)
{
    Account acc = {0}, existing;
    acc.number = readNumber("New account number: ");
    if (acc.number < 0) {
        printf("Invalid account number.\n");
        return;
    }
    if (findAccount(acc.number, &existing, NULL)) {
        printf("That account number already exists.\n");
        return;
    }
    readLine("Account holder name: ", acc.name, NAME_LEN);
    if (acc.name[0] == '\0') {
        printf("Name cannot be empty.\n");
        return;
    }
    FILE *fp = fopen(DATA_FILE, "ab");
    if (!fp) {
        perror("Could not open data file");
        return;
    }
    int ok = fwrite(&acc, sizeof acc, 1, fp) == 1;
    if (fclose(fp) != 0)
        ok = 0;
    printf(ok ? "Account created.\n" : "Could not save the account.\n");
}

static int selectAccount(Account *acc, long *pos)
{
    int number = readNumber("Account number: ");
    if (number < 0 || !findAccount(number, acc, pos)) {
        printf("Account not found.\n");
        return 0;
    }
    return 1;
}

static void deposit(void)
{
    Account acc;
    long pos;
    if (!selectAccount(&acc, &pos))
        return;
    long long amount = readAmount("Amount to deposit: ");
    if (amount < 0) {
        printf("Invalid amount.\n");
        return;
    }
    acc.balance += amount;
    if (!updateAccount(&acc, pos)) {
        printf("Could not save the transaction.\n");
        return;
    }
    printf("Deposit successful. ");
    printBalance(acc.balance);
}

static void withdraw(void)
{
    Account acc;
    long pos;
    if (!selectAccount(&acc, &pos))
        return;
    long long amount = readAmount("Amount to withdraw: ");
    if (amount < 0) {
        printf("Invalid amount.\n");
        return;
    }
    if (amount > acc.balance) {
        printf("Insufficient funds. ");
        printBalance(acc.balance);
        return;
    }
    acc.balance -= amount;
    if (!updateAccount(&acc, pos)) {
        printf("Could not save the transaction.\n");
        return;
    }
    printf("Withdrawal successful. ");
    printBalance(acc.balance);
}

static void balanceEnquiry(void)
{
    Account acc;
    long pos;
    if (!selectAccount(&acc, &pos))
        return;
    printf("Holder: %s\n", acc.name);
    printBalance(acc.balance);
}

int main(void)
{
    for (;;) {
        printf("\n=== Bank Account Management System ===\n"
               "1. Create Account\n2. Deposit\n3. Withdraw\n"
               "4. Balance Enquiry\n5. Exit\n");
        switch (readNumber("Choice: ")) {
        case 1: createAccount(); break;
        case 2: deposit(); break;
        case 3: withdraw(); break;
        case 4: balanceEnquiry(); break;
        case 5: printf("Goodbye!\n"); return 0;
        default: printf("Please enter a number from 1 to 5.\n");
        }
    }
}