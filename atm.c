#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 100
#define START_ACC_NUM 1001

typedef struct {
    char username[50];
    char password[50];
    int accountNumber;
    int pin;
    float balance;
} User;

User users[MAX_USERS];
int totalUsers = 0;
int loggedInIndex = -1;

// Load users from file
void loadUsers() {
    FILE *file = fopen("users.txt", "r");
    if (!file) return;

    while (fscanf(file, "%s %s %d %d %f",
                  users[totalUsers].username,
                  users[totalUsers].password,
                  &users[totalUsers].accountNumber,
                  &users[totalUsers].pin,
                  &users[totalUsers].balance) != EOF) {
        totalUsers++;
    }

    fclose(file);
}

// Save users to file
void saveUsers() {
    FILE *file = fopen("users.txt", "w");
    if (!file) {
        printf("Error saving user data!\n");
        return;
    }

    for (int i = 0; i < totalUsers; i++) {
        fprintf(file, "%s %s %d %d %.2f\n",
                users[i].username,
                users[i].password,
                users[i].accountNumber,
                users[i].pin,
                users[i].balance);
    }

    fclose(file);
}

// Register new user
void registerUser() {
    User newUser;
    printf("\n==== Account Registration ====\n");
    printf("Enter username: ");
    scanf("%s", newUser.username);
    printf("Enter password: ");
    scanf("%s", newUser.password);
    printf("Choose a 4-digit PIN: ");
    scanf("%d", &newUser.pin);
    printf("Enter initial deposit amount: ₹");
    scanf("%f", &newUser.balance);

    // Generate unique account number
    int maxAcc = START_ACC_NUM;
    for (int i = 0; i < totalUsers; i++) {
        if (users[i].accountNumber >= maxAcc)
            maxAcc = users[i].accountNumber + 1;
    }

    newUser.accountNumber = maxAcc;
    users[totalUsers++] = newUser;
    saveUsers();

    printf("\n✅ Account created successfully!\n");
    printf("Your account number is: %d\n", newUser.accountNumber);
}

// Authenticate login
int login() {
    int accNo, pin;
    printf("\n==== Login ====\n");
    printf("Enter Account Number: ");
    scanf("%d", &accNo);
    printf("Enter PIN: ");
    scanf("%d", &pin);

    for (int i = 0; i < totalUsers; i++) {
        if (users[i].accountNumber == accNo && users[i].pin == pin) {
            loggedInIndex = i;
            printf("\n✅ Login successful. Welcome, %s!\n", users[i].username);
            return 1;
        }
    }

    printf("❌ Invalid account number or PIN.\n");
    return 0;
}

// ATM operations
void checkBalance() {
    printf("Your balance: ₹%.2f\n", users[loggedInIndex].balance);
}

void deposit() {
    float amount;
    printf("Enter amount to deposit: ₹");
    scanf("%f", &amount);
    if (amount <= 0) {
        printf("Invalid amount.\n");
        return;
    }
    users[loggedInIndex].balance += amount;
    printf("✅ ₹%.2f deposited successfully.\n", amount);
    saveUsers();
}

void withdraw() {
    float amount;
    printf("Enter amount to withdraw: ₹");
    scanf("%f", &amount);
    if (amount <= 0 || amount > users[loggedInIndex].balance) {
        printf("❌ Invalid or insufficient funds.\n");
        return;
    }
    users[loggedInIndex].balance -= amount;
    printf("✅ ₹%.2f withdrawn successfully.\n", amount);
    saveUsers();
}

void changePIN() {
    int oldPIN, newPIN;
    printf("Enter current PIN: ");
    scanf("%d", &oldPIN);
    if (oldPIN != users[loggedInIndex].pin) {
        printf("❌ Incorrect current PIN.\n");
        return;
    }
    printf("Enter new PIN: ");
    scanf("%d", &newPIN);
    users[loggedInIndex].pin = newPIN;
    printf("✅ PIN changed successfully.\n");
    saveUsers();
}

void atmMenu() {
    int choice;
    do {
        printf("\n===== ATM Menu =====\n");
        printf("1. Check Balance\n");
        printf("2. Deposit\n");
        printf("3. Withdraw\n");
        printf("4. Change PIN\n");
        printf("5. Logout\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: checkBalance(); break;
            case 2: deposit(); break;
            case 3: withdraw(); break;
            case 4: changePIN(); break;
            case 5: printf("Logging out...\n"); break;
            default: printf("Invalid option. Try again.\n");
        }
    } while (choice != 5);
}

// Main menu
int main() {
    loadUsers();

    int option;
    do {
        printf("\n======= ATM SYSTEM =======\n");
        printf("1. Register New Account\n");
        printf("2. Login to Existing Account\n");
        printf("3. Exit\n");
        printf("Select an option: ");
        scanf("%d", &option);

        switch (option) {
            case 1:
                registerUser();
                break;
            case 2:
                if (login())
                    atmMenu();
                break;
            case 3:
                printf("Exiting... Thank you!\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (option != 3);

    return 0;
}
