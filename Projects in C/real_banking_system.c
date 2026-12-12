#define _CRT_SECURE_NO_WARNINGS

#include <conio.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>
#include <wincrypt.h>

#ifndef CALG_SHA_256
#define CALG_SHA_256 0x0000800c
#endif

#define DATABASE_FILE "bank_data.txt"
#define TEMP_DATABASE_FILE "bank_data.tmp"
#define MAX_ACCOUNTS 500
#define MAX_TRANSACTIONS 10000
#define NAME_LENGTH 81
#define NOTE_LENGTH 81
#define PIN_LENGTH 6
#define SALT_LENGTH 16
#define HASH_LENGTH 32
#define MAX_AMOUNT_CENTS INT64_C(1000000000000)

typedef struct {
    uint64_t account_number;
    char name[NAME_LENGTH];
    unsigned char pin_salt[SALT_LENGTH];
    unsigned char pin_hash[HASH_LENGTH];
    int64_t balance_cents;
} Account;

typedef struct {
    uint64_t account_number;
    uint64_t related_account;
    int64_t amount_cents;
    int64_t timestamp;
    char type[24];
    char note[NOTE_LENGTH];
} Transaction;

typedef struct {
    char magic[8];
    uint32_t version;
    uint32_t account_count;
    uint32_t transaction_count;
    uint64_t next_account_number;
} DatabaseHeader;

static Account accounts[MAX_ACCOUNTS];
static Transaction transactions[MAX_TRANSACTIONS];
static size_t account_count;
static size_t transaction_count;
static uint64_t next_account_number = UINT64_C(1000000001);

static int hash_pin(const unsigned char salt[SALT_LENGTH],
                    const char pin[PIN_LENGTH + 1],
                    unsigned char output[HASH_LENGTH])
{
    HCRYPTPROV provider = 0;
    HCRYPTHASH hash = 0;
    DWORD hash_length = HASH_LENGTH;
    int success = 0;

    if (!CryptAcquireContext(&provider, NULL, NULL, PROV_RSA_AES, CRYPT_VERIFYCONTEXT)) {
        fprintf(stderr, "Unable to initialize the Windows cryptography provider (error %lu).\n",
                (unsigned long)GetLastError());
        return 0;
    }
    if (!CryptCreateHash(provider, CALG_SHA_256, 0, 0, &hash)) {
        fprintf(stderr, "Unable to create a PIN hash (error %lu).\n",
                (unsigned long)GetLastError());
        goto cleanup;
    }
    if (!CryptHashData(hash, (BYTE *)salt, SALT_LENGTH, 0) ||
        !CryptHashData(hash, (BYTE *)pin, PIN_LENGTH, 0)) {
        fprintf(stderr, "Unable to hash the PIN (error %lu).\n",
                (unsigned long)GetLastError());
        goto cleanup;
    }
    if (!CryptGetHashParam(hash, HP_HASHVAL, output, &hash_length, 0) ||
        hash_length != HASH_LENGTH) {
        fprintf(stderr, "Unable to retrieve the PIN hash (error %lu).\n",
                (unsigned long)GetLastError());
        goto cleanup;
    }
    success = 1;

cleanup:
    if (hash != 0) {
        CryptDestroyHash(hash);
    }
    if (provider != 0) {
        CryptReleaseContext(provider, 0);
    }
    return success;
}

static int generate_salt(unsigned char salt[SALT_LENGTH])
{
    HCRYPTPROV provider = 0;
    int success = 0;

    if (!CryptAcquireContext(&provider, NULL, NULL, PROV_RSA_AES, CRYPT_VERIFYCONTEXT)) {
        fprintf(stderr, "Unable to initialize the Windows cryptography provider (error %lu).\n",
                (unsigned long)GetLastError());
        return 0;
    }
    success = CryptGenRandom(provider, SALT_LENGTH, salt) != 0;
    if (!success) {
        fprintf(stderr, "Unable to generate a random PIN salt (error %lu).\n",
                (unsigned long)GetLastError());
    }
    CryptReleaseContext(provider, 0);
    return success;
}

static int read_line(const char *prompt, char *buffer, size_t capacity)
{
    size_t length;
    int ch;

    printf("%s", prompt);
    if (fgets(buffer, (int)capacity, stdin) == NULL) {
        return 0;
    }

    length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[--length] = '\0';
    } else if (!feof(stdin)) {
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
        printf("Input is too long. Please try again.\n");
        return -1;
    }

    if (length > 0 && buffer[length - 1] == '\r') {
        buffer[--length] = '\0';
    }
    while (length > 0 && isspace((unsigned char)buffer[length - 1])) {
        buffer[--length] = '\0';
    }
    {
        size_t start = 0;
        while (isspace((unsigned char)buffer[start])) {
            ++start;
        }
        if (start > 0) {
            memmove(buffer, buffer + start, strlen(buffer + start) + 1);
        }
    }
    return 1;
}

static int read_pin(char pin[PIN_LENGTH + 1])
{
    size_t length = 0;
    int ch;
    DWORD console_mode;

    if (!GetConsoleMode(GetStdHandle(STD_INPUT_HANDLE), &console_mode)) {
        char input[32];
        size_t i;
        int result = read_line("Enter your 6-digit PIN: ", input, sizeof(input));
        if (result != 1 || strlen(input) != PIN_LENGTH) {
            memset(input, 0, sizeof(input));
            return 0;
        }
        for (i = 0; i < PIN_LENGTH; ++i) {
            if (input[i] < '0' || input[i] > '9') {
                memset(input, 0, sizeof(input));
                return 0;
            }
        }
        memcpy(pin, input, PIN_LENGTH);
        pin[PIN_LENGTH] = '\0';
        memset(input, 0, sizeof(input));
        return 1;
    }

    printf("Enter your 6-digit PIN: ");
    for (;;) {
        ch = _getch();
        if (ch == '\r' || ch == '\n') {
            break;
        }
        if (ch == '\b') {
            if (length > 0) {
                --length;
                printf("\b \b");
            }
            continue;
        }
        if (ch >= '0' && ch <= '9' && length < PIN_LENGTH) {
            pin[length++] = (char)ch;
            putchar('*');
        }
    }
    putchar('\n');
    pin[length] = '\0';
    return length == PIN_LENGTH;
}

static int parse_money(const char *text, int64_t *cents)
{
    const unsigned char *cursor = (const unsigned char *)text;
    int64_t dollars = 0;
    int fractional_digits = 0;
    int fractional_value = 0;
    int64_t max_dollars = MAX_AMOUNT_CENTS / 100;

    if (*cursor == '\0') {
        return 0;
    }
    while (*cursor >= '0' && *cursor <= '9') {
        int digit = *cursor++ - '0';
        if (dollars > (max_dollars - digit) / 10) {
            return 0;
        }
        dollars = dollars * 10 + digit;
    }
    if (*cursor == '.') {
        ++cursor;
        while (*cursor >= '0' && *cursor <= '9' && fractional_digits < 2) {
            fractional_value = fractional_value * 10 + (*cursor++ - '0');
            ++fractional_digits;
        }
        if (fractional_digits == 0 || (*cursor >= '0' && *cursor <= '9')) {
            return 0;
        }
    }
    if (*cursor != '\0') {
        return 0;
    }
    if (fractional_digits == 1) {
        fractional_value *= 10;
    }
    *cents = dollars * 100 + fractional_value;
    return *cents > 0 && *cents <= MAX_AMOUNT_CENTS;
}

static int read_money(const char *prompt, int64_t *amount_cents)
{
    char input[64];
    int result;

    for (;;) {
        result = read_line(prompt, input, sizeof(input));
        if (result == 0) {
            return 0;
        }
        if (result < 0) {
            continue;
        }
        if (parse_money(input, amount_cents)) {
            return 1;
        }
        printf("Enter a positive amount up to $10,000,000,000.00, with at most 2 decimals.\n");
    }
}

static void print_money(int64_t cents)
{
    printf("$%lld.%02lld", (long long)(cents / 100), (long long)(cents % 100));
}

static int read_menu_choice(const char *prompt, int minimum, int maximum, int *choice)
{
    char input[32];
    char *end;
    long value;
    int result;

    for (;;) {
        result = read_line(prompt, input, sizeof(input));
        if (result == 0) {
            return 0;
        }
        if (result < 0) {
            continue;
        }
        errno = 0;
        value = strtol(input, &end, 10);
        while (isspace((unsigned char)*end)) {
            ++end;
        }
        if (errno == 0 && end != input && *end == '\0' &&
            value >= minimum && value <= maximum) {
            *choice = (int)value;
            return 1;
        }
        printf("Choose a number from %d to %d.\n", minimum, maximum);
    }
}

static int read_account_number(const char *prompt, uint64_t *number)
{
    char input[32];
    char *end;
    unsigned long long value;
    int result;

    for (;;) {
        result = read_line(prompt, input, sizeof(input));
        if (result == 0) {
            return 0;
        }
        if (result < 0) {
            continue;
        }
        errno = 0;
        value = strtoull(input, &end, 10);
        while (isspace((unsigned char)*end)) {
            ++end;
        }
        if (errno == 0 && end != input && *end == '\0' &&
            input[0] != '-' && value > 0) {
            *number = (uint64_t)value;
            return 1;
        }
        printf("Enter a valid account number.\n");
    }
}

static Account *find_account(uint64_t number)
{
    size_t i;
    for (i = 0; i < account_count; ++i) {
        if (accounts[i].account_number == number) {
            return &accounts[i];
        }
    }
    return NULL;
}

static int save_database(void)
{
    FILE *file;
    DatabaseHeader header;
    int okay = 1;

    memset(&header, 0, sizeof(header));
    memcpy(header.magic, "CBANK001", 8);
    header.version = 1;
    header.account_count = (uint32_t)account_count;
    header.transaction_count = (uint32_t)transaction_count;
    header.next_account_number = next_account_number;

    file = fopen(TEMP_DATABASE_FILE, "wb");
    if (file == NULL) {
        perror("Unable to create the temporary database");
        return 0;
    }
    if (fwrite(&header, sizeof(header), 1, file) != 1 ||
        (account_count > 0 &&
         fwrite(accounts, sizeof(accounts[0]), account_count, file) != account_count) ||
        (transaction_count > 0 &&
         fwrite(transactions, sizeof(transactions[0]), transaction_count, file) != transaction_count) ||
        fflush(file) != 0) {
        perror("Unable to write the database");
        okay = 0;
    }
    if (fclose(file) != 0) {
        perror("Unable to close the database");
        okay = 0;
    }
    if (!okay) {
        remove(TEMP_DATABASE_FILE);
        return 0;
    }
    if (!MoveFileExA(TEMP_DATABASE_FILE, DATABASE_FILE,
                     MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
        fprintf(stderr, "Unable to safely replace the database (Windows error %lu).\n",
                (unsigned long)GetLastError());
        remove(TEMP_DATABASE_FILE);
        return 0;
    }
    return 1;
}

static int load_database(void)
{
    FILE *file = fopen(DATABASE_FILE, "rb");
    DatabaseHeader header;

    if (file == NULL) {
        if (errno == ENOENT) {
            return 1;
        }
        perror("Unable to open the database");
        return 0;
    }
    if (fread(&header, sizeof(header), 1, file) != 1 ||
        memcmp(header.magic, "CBANK001", 8) != 0 ||
        header.version != 1 ||
        header.account_count > MAX_ACCOUNTS ||
        header.transaction_count > MAX_TRANSACTIONS ||
        header.next_account_number < UINT64_C(1000000001)) {
        fprintf(stderr, "The database is invalid or uses an unsupported format.\n");
        fclose(file);
        return 0;
    }
    if ((header.account_count > 0 &&
         fread(accounts, sizeof(accounts[0]), header.account_count, file) != header.account_count) ||
        (header.transaction_count > 0 &&
         fread(transactions, sizeof(transactions[0]), header.transaction_count, file) != header.transaction_count) ||
        fgetc(file) != EOF) {
        fprintf(stderr, "The database is incomplete or contains unexpected data.\n");
        fclose(file);
        return 0;
    }
    if (fclose(file) != 0) {
        perror("Unable to close the database");
        return 0;
    }

    account_count = header.account_count;
    transaction_count = header.transaction_count;
    next_account_number = header.next_account_number;

    {
        size_t i;
        for (i = 0; i < account_count; ++i) {
            if (accounts[i].account_number == 0 ||
                memchr(accounts[i].name, '\0', NAME_LENGTH) == NULL ||
                accounts[i].balance_cents < 0 ||
                accounts[i].balance_cents > MAX_AMOUNT_CENTS) {
                fprintf(stderr, "The database contains an invalid account record.\n");
                return 0;
            }
        }
        for (i = 0; i < transaction_count; ++i) {
            if (find_account(transactions[i].account_number) == NULL ||
                memchr(transactions[i].type, '\0', sizeof(transactions[i].type)) == NULL ||
                memchr(transactions[i].note, '\0', NOTE_LENGTH) == NULL) {
                fprintf(stderr, "The database contains an invalid transaction record.\n");
                return 0;
            }
        }
    }
    return 1;
}

static int append_transaction(uint64_t account_number, uint64_t related_account,
                              int64_t amount_cents, const char *type, const char *note)
{
    Transaction *transaction;

    if (transaction_count >= MAX_TRANSACTIONS) {
        printf("The transaction history is full. No changes were made.\n");
        return 0;
    }
    transaction = &transactions[transaction_count++];
    memset(transaction, 0, sizeof(*transaction));
    transaction->account_number = account_number;
    transaction->related_account = related_account;
    transaction->amount_cents = amount_cents;
    transaction->timestamp = (int64_t)time(NULL);
    snprintf(transaction->type, sizeof(transaction->type), "%s", type);
    snprintf(transaction->note, sizeof(transaction->note), "%s", note);
    return 1;
}

static void print_transaction(const Transaction *transaction, size_t index)
{
    time_t timestamp = (time_t)transaction->timestamp;
    struct tm *local = localtime(&timestamp);
    char date[32] = "Unknown date";

    if (local != NULL) {
        strftime(date, sizeof(date), "%Y-%m-%d %H:%M", local);
    }
    printf("%4zu  %-16s  %s  ", index + 1, transaction->type, date);
    print_money(transaction->amount_cents);
    if (transaction->related_account != 0) {
        printf("  | Related account: %llu",
               (unsigned long long)transaction->related_account);
    }
    printf("  | %s\n", transaction->note);
}

static int create_account(void)
{
    Account *account;
    char name[NAME_LENGTH];
    char pin[PIN_LENGTH + 1];
    char confirm[PIN_LENGTH + 1];
    size_t i;
    int result;

    if (account_count >= MAX_ACCOUNTS) {
        printf("The demo has reached its account limit.\n");
        return 1;
    }
    for (;;) {
        result = read_line("Full name: ", name, sizeof(name));
        if (result == 0) {
            return 0;
        }
        if (result < 0) {
            continue;
        }
        if (strlen(name) < 2) {
            printf("Enter a name with at least 2 characters.\n");
            continue;
        }
        for (i = 0; name[i] != '\0'; ++i) {
            if (iscntrl((unsigned char)name[i])) {
                break;
            }
        }
        if (name[i] == '\0') {
            break;
        }
        printf("The name contains an unsupported control character.\n");
    }
    if (!read_pin(pin)) {
        printf("The PIN must contain exactly 6 digits.\n");
        return 1;
    }
    if (!read_pin(confirm)) {
        printf("The PIN must contain exactly 6 digits.\n");
        return 1;
    }
    if (memcmp(pin, confirm, PIN_LENGTH) != 0) {
        printf("The PINs do not match. No account was created.\n");
        return 1;
    }

    account = &accounts[account_count];
    memset(account, 0, sizeof(*account));
    account->account_number = next_account_number;
    snprintf(account->name, sizeof(account->name), "%s", name);
    if (!generate_salt(account->pin_salt) ||
        !hash_pin(account->pin_salt, pin, account->pin_hash)) {
        memset(pin, 0, sizeof(pin));
        memset(confirm, 0, sizeof(confirm));
        return 1;
    }
    memset(pin, 0, sizeof(pin));
    memset(confirm, 0, sizeof(confirm));

    ++account_count;
    ++next_account_number;
    if (!append_transaction(account->account_number, 0, 0,
                            "ACCOUNT_OPENED", "Demo account created")) {
        --account_count;
        --next_account_number;
        return 1;
    }
    if (!save_database()) {
        --transaction_count;
        --account_count;
        --next_account_number;
        memset(account, 0, sizeof(*account));
        printf("Account creation was canceled because the database could not be saved.\n");
        return 1;
    }

    printf("\nAccount created for %s.\n", account->name);
    printf("Your account number is: %llu\n",
           (unsigned long long)account->account_number);
    printf("Opening balance: $0.00\n");
    return 1;
}

static Account *login(void)
{
    uint64_t number;
    Account *account;
    char pin[PIN_LENGTH + 1];
    unsigned char candidate[HASH_LENGTH];
    unsigned char difference;
    int attempt;

    if (!read_account_number("Account number: ", &number)) {
        return NULL;
    }
    account = find_account(number);
    for (attempt = 0; attempt < 3; ++attempt) {
        if (!read_pin(pin)) {
            printf("The PIN must contain exactly 6 digits.\n");
            memset(pin, 0, sizeof(pin));
            continue;
        }
        if (account == NULL) {
            memset(pin, 0, sizeof(pin));
            continue;
        }
        if (!hash_pin(account->pin_salt, pin, candidate)) {
            memset(pin, 0, sizeof(pin));
            return NULL;
        }
        memset(pin, 0, sizeof(pin));
        difference = 0;
        {
            size_t i;
            for (i = 0; i < HASH_LENGTH; ++i) {
                difference |= (unsigned char)(candidate[i] ^ account->pin_hash[i]);
            }
        }
        memset(candidate, 0, sizeof(candidate));
        if (difference == 0) {
            printf("\nWelcome, %s.\n", account->name);
            return account;
        }
        printf("Account number or PIN is incorrect.\n");
    }
    printf("Sign-in attempt limit reached.\n");
    return NULL;
}

static int deposit(Account *account)
{
    int64_t amount;
    int64_t previous_balance;
    size_t previous_transactions;

    if (!read_money("Deposit amount: $", &amount)) {
        return 0;
    }
    if (account->balance_cents > MAX_AMOUNT_CENTS - amount) {
        printf("That deposit exceeds the account balance limit.\n");
        return 1;
    }
    previous_balance = account->balance_cents;
    previous_transactions = transaction_count;
    account->balance_cents += amount;
    if (!append_transaction(account->account_number, 0, amount,
                            "DEPOSIT", "Simulated cash deposit")) {
        account->balance_cents = previous_balance;
        return 1;
    }
    if (!save_database()) {
        account->balance_cents = previous_balance;
        transaction_count = previous_transactions;
        printf("Deposit canceled because the database could not be saved.\n");
        return 1;
    }
    printf("Deposit recorded. New balance: ");
    print_money(account->balance_cents);
    printf("\n");
    return 1;
}

static int withdraw(Account *account)
{
    int64_t amount;
    int64_t previous_balance;
    size_t previous_transactions;

    if (!read_money("Withdrawal amount: $", &amount)) {
        return 0;
    }
    if (amount > account->balance_cents) {
        printf("Insufficient funds. No overdraft is available in this demo.\n");
        return 1;
    }
    previous_balance = account->balance_cents;
    previous_transactions = transaction_count;
    account->balance_cents -= amount;
    if (!append_transaction(account->account_number, 0, amount,
                            "WITHDRAWAL", "Simulated cash withdrawal")) {
        account->balance_cents = previous_balance;
        return 1;
    }
    if (!save_database()) {
        account->balance_cents = previous_balance;
        transaction_count = previous_transactions;
        printf("Withdrawal canceled because the database could not be saved.\n");
        return 1;
    }
    printf("Withdrawal recorded. New balance: ");
    print_money(account->balance_cents);
    printf("\n");
    return 1;
}

static int transfer(Account *account)
{
    uint64_t destination_number;
    Account *destination;
    int64_t amount;
    int64_t source_balance;
    int64_t destination_balance;
    size_t previous_transactions;

    if (!read_account_number("Recipient account number: ", &destination_number)) {
        return 0;
    }
    destination = find_account(destination_number);
    if (destination == NULL) {
        printf("Recipient account was not found. No transfer was made.\n");
        return 1;
    }
    if (destination == account) {
        printf("You cannot transfer to the same account.\n");
        return 1;
    }
    if (!read_money("Transfer amount: $", &amount)) {
        return 0;
    }
    if (amount > account->balance_cents) {
        printf("Insufficient funds. No transfer was made.\n");
        return 1;
    }
    if (destination->balance_cents > MAX_AMOUNT_CENTS - amount) {
        printf("The recipient balance limit would be exceeded.\n");
        return 1;
    }
    if (transaction_count > MAX_TRANSACTIONS - 2) {
        printf("The transaction history is full. No transfer was made.\n");
        return 1;
    }

    source_balance = account->balance_cents;
    destination_balance = destination->balance_cents;
    previous_transactions = transaction_count;
    account->balance_cents -= amount;
    destination->balance_cents += amount;
    if (!append_transaction(account->account_number, destination_number, amount,
                            "TRANSFER_OUT", "Funds transferred")) {
        account->balance_cents = source_balance;
        destination->balance_cents = destination_balance;
        transaction_count = previous_transactions;
        return 1;
    }
    if (!append_transaction(destination->account_number, account->account_number,
                            amount, "TRANSFER_IN", "Funds received")) {
        account->balance_cents = source_balance;
        destination->balance_cents = destination_balance;
        transaction_count = previous_transactions;
        return 1;
    }
    if (!save_database()) {
        account->balance_cents = source_balance;
        destination->balance_cents = destination_balance;
        transaction_count = previous_transactions;
        printf("Transfer canceled because the database could not be saved.\n");
        return 1;
    }
    printf("Transfer complete. New balance: ");
    print_money(account->balance_cents);
    printf("\n");
    return 1;
}

static int pay_bill(Account *account)
{
    char payee[NOTE_LENGTH];
    int64_t amount;
    int64_t previous_balance;
    size_t previous_transactions;
    int result;

    for (;;) {
        result = read_line("Payee / biller name: ", payee, sizeof(payee));
        if (result == 0) {
            return 0;
        }
        if (result < 0) {
            continue;
        }
        if (payee[0] != '\0') {
            break;
        }
        printf("Enter a payee name.\n");
    }
    if (!read_money("Payment amount: $", &amount)) {
        return 0;
    }
    if (amount > account->balance_cents) {
        printf("Insufficient funds. No payment was made.\n");
        return 1;
    }

    previous_balance = account->balance_cents;
    previous_transactions = transaction_count;
    account->balance_cents -= amount;
    if (!append_transaction(account->account_number, 0, amount,
                            "BILL_PAYMENT", payee)) {
        account->balance_cents = previous_balance;
        return 1;
    }
    if (!save_database()) {
        account->balance_cents = previous_balance;
        transaction_count = previous_transactions;
        printf("Payment canceled because the database could not be saved.\n");
        return 1;
    }
    printf("Simulated bill payment to \"%s\" recorded. New balance: ", payee);
    print_money(account->balance_cents);
    printf("\n");
    return 1;
}

static void show_overview(const Account *account)
{
    size_t i;
    size_t shown = 0;

    printf("\n+--------------------------------------------------+\n");
    printf("| Account overview                                 |\n");
    printf("+--------------------------------------------------+\n");
    printf("  Name:    %s\n", account->name);
    printf("  Account: %llu\n", (unsigned long long)account->account_number);
    printf("  Balance: ");
    print_money(account->balance_cents);
    printf("\n\n  Recent activity:\n");
    for (i = transaction_count; i > 0 && shown < 5; --i) {
        if (transactions[i - 1].account_number == account->account_number) {
            print_transaction(&transactions[i - 1], shown);
            ++shown;
        }
    }
    if (shown == 0) {
        printf("  No transactions yet.\n");
    }
}

static void show_statement(const Account *account)
{
    size_t i;
    size_t shown = 0;

    printf("\nStatement for %s | Account %llu\n",
           account->name, (unsigned long long)account->account_number);
    printf("Current balance: ");
    print_money(account->balance_cents);
    printf("\n\n #    Type              Date                 Amount\n");
    printf("---------------------------------------------------------------\n");
    for (i = 0; i < transaction_count; ++i) {
        if (transactions[i].account_number == account->account_number) {
            print_transaction(&transactions[i], shown);
            ++shown;
        }
    }
    if (shown == 0) {
        printf("No transactions available.\n");
    }
    printf("---------------------------------------------------------------\n");
    printf("%zu transaction(s)\n", shown);
}

static int account_menu(Account *account)
{
    int choice;

    for (;;) {
        printf("\n========== CUSTOMER DASHBOARD ==========\n");
        printf("1. Account overview\n");
        printf("2. Deposit (simulated)\n");
        printf("3. Withdraw (simulated)\n");
        printf("4. Transfer to another demo account\n");
        printf("5. Pay a bill (simulated)\n");
        printf("6. Transaction statement\n");
        printf("7. Sign out\n");
        if (!read_menu_choice("Select an option: ", 1, 7, &choice)) {
            return 0;
        }
        switch (choice) {
        case 1:
            show_overview(account);
            break;
        case 2:
            if (!deposit(account)) {
                return 0;
            }
            break;
        case 3:
            if (!withdraw(account)) {
                return 0;
            }
            break;
        case 4:
            if (!transfer(account)) {
                return 0;
            }
            break;
        case 5:
            if (!pay_bill(account)) {
                return 0;
            }
            break;
        case 6:
            show_statement(account);
            break;
        case 7:
            printf("Signed out.\n");
            return 1;
        }
    }
}

int main(void)
{
    int choice;
    Account *account;

    printf("====================================================\n");
    printf("             NORTHSTAR BANKING DEMO\n");
    printf("====================================================\n");
    printf("Educational local simulation only - no real funds.\n");
    printf("Do not enter real PINs or personal/financial data.\n");

    if (!load_database()) {
        fprintf(stderr, "Startup stopped to protect the existing database.\n");
        return EXIT_FAILURE;
    }
    printf("Local demo database: %s (%zu account(s))\n",
           DATABASE_FILE, account_count);

    for (;;) {
        printf("\n================= WELCOME =================\n");
        printf("1. Open a demo account\n");
        printf("2. Sign in\n");
        printf("3. Exit\n");
        if (!read_menu_choice("Select an option: ", 1, 3, &choice)) {
            printf("\nGoodbye.\n");
            return EXIT_SUCCESS;
        }
        switch (choice) {
        case 1:
            if (!create_account()) {
                printf("\nGoodbye.\n");
                return EXIT_SUCCESS;
            }
            break;
        case 2:
            account = login();
            if (account != NULL && !account_menu(account)) {
                printf("\nGoodbye.\n");
                return EXIT_SUCCESS;
            }
            break;
        case 3:
            printf("Goodbye.\n");
            return EXIT_SUCCESS;
        }
    }
}