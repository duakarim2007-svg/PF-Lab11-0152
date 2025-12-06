#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

struct Transaction {
    char type[10];
    float amount;
    char date[20];
};

struct Account {
    char name[100];
    int accNo;
    char type[20];
    float balance;
    float interestRate;
    int minBalance;
    char creationDate[20];
    char lastTransactionDate[20];
    struct Transaction *history;
    int transCount;
};

void addTransaction(struct Account *acc, const char *type, float amount) {
    acc->transCount++;
    acc->history = realloc(acc->history, acc->transCount * sizeof(struct Transaction));
    strcpy(acc->history[acc->transCount - 1].type, type);
    acc->history[acc->transCount - 1].amount = amount;
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    sprintf(acc->history[acc->transCount - 1].date, "%02d-%02d-%04d", tm.tm_mday, tm.tm_mon + 1, tm.tm_year + 1900);
    strcpy(acc->lastTransactionDate, acc->history[acc->transCount - 1].date);
}

int main() {
    int n, i, choice, accQuery;
    struct Account *accounts;

    printf("Enter number of accounts: ");
    scanf("%d", &n);
    getchar();

    accounts = malloc(n * sizeof(struct Account));
    for (i = 0; i < n; i++) {
        accounts[i].history = NULL;
        accounts[i].transCount = 0;

        printf("Enter name: ");
        fgets(accounts[i].name, 100, stdin);
        int len = strlen(accounts[i].name);
        if (accounts[i].name[len - 1] == '\n') accounts[i].name[len - 1] = '\0';

        printf("Enter account number: ");
        scanf("%d", &accounts[i].accNo);
        getchar();

        printf("Enter account type (Savings/Current/Fixed Deposit): ");
        fgets(accounts[i].type, 20, stdin);
        len = strlen(accounts[i].type);
        if (accounts[i].type[len - 1] == '\n') accounts[i].type[len - 1] = '\0';

        if (strcmp(accounts[i].type, "Savings") == 0) {
            accounts[i].minBalance = 1000;
            accounts[i].interestRate = 4;
        } else if (strcmp(accounts[i].type, "Current") == 0) {
            accounts[i].minBalance = 5000;
            accounts[i].interestRate = 0;
        } else if (strcmp(accounts[i].type, "Fixed Deposit") == 0) {
            accounts[i].minBalance = 10000;
            accounts[i].interestRate = 7;
        }

        do {
            printf("Enter initial balance (min $%d): ", accounts[i].minBalance);
            scanf("%f", &accounts[i].balance);
            getchar();
        } while (accounts[i].balance < accounts[i].minBalance);

        time_t t = time(NULL);
        struct tm tm = *localtime(&t);
        sprintf(accounts[i].creationDate, "%02d-%02d-%04d", tm.tm_mday, tm.tm_mon + 1, tm.tm_year + 1900);
        strcpy(accounts[i].lastTransactionDate, accounts[i].creationDate);
        addTransaction(&accounts[i], "Deposit", accounts[i].balance);
    }

    while (1) {
        printf("\n1. Display Accounts\n2. Deposit\n3. Withdraw\n4. Show Transaction History\n5. Exit\nChoose: ");
        scanf("%d", &choice);
        getchar();

        if (choice == 1) {
            for (i = 0; i < n; i++)
                printf("%s | AccNo: %d | Type: %s | Balance: %.2f | Created: %s | Last Trans: %s\n",
                       accounts[i].name, accounts[i].accNo, accounts[i].type, accounts[i].balance,
                       accounts[i].creationDate, accounts[i].lastTransactionDate);
        }

        else if (choice == 2) {
            printf("Enter account number: ");
            scanf("%d", &accQuery);
            getchar();
            for (i = 0; i < n; i++) {
                if (accounts[i].accNo == accQuery) {
                    float amt;
                    printf("Enter deposit amount: ");
                    scanf("%f", &amt);
                    getchar();
                    accounts[i].balance += amt;
                    addTransaction(&accounts[i], "Deposit", amt);
                    printf("New balance: %.2f\n", accounts[i].balance);
                    break;
                }
            }
        }

        else if (choice == 3) {
            printf("Enter account number: ");
            scanf("%d", &accQuery);
            getchar();
            for (i = 0; i < n; i++) {
                if (accounts[i].accNo == accQuery) {
                    float amt;
                    printf("Enter withdrawal amount: ");
                    scanf("%f", &amt);
                    getchar();
                    if (accounts[i].balance - amt >= accounts[i].minBalance) {
                        accounts[i].balance -= amt;
                        addTransaction(&accounts[i], "Withdrawal", amt);
                        printf("New balance: %.2f\n", accounts[i].balance);
                    } else printf("Cannot withdraw. Minimum balance required.\n");
                    break;
                }
            }
        }

        else if (choice == 4) {
            printf("Enter account number: ");
            scanf("%d", &accQuery);
            getchar();
            for (i = 0; i < n; i++) {
                if (accounts[i].accNo == accQuery) {
                    int j;
                    for (j = 0; j < accounts[i].transCount; j++)
                        printf("%s | %.2f | %s\n", accounts[i].history[j].type, accounts[i].history[j].amount, accounts[i].history[j].date);
                    break;
                }
            }
        }

        else if (choice == 5) break;
    }

    for (i = 0; i < n; i++) free(accounts[i].history);
    free(accounts);
    return 0;
}

