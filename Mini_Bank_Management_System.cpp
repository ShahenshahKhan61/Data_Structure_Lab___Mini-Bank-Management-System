#include <iostream>
#include <string>
using namespace std;

struct Account {
    int accNo;
    string name;
    float balance;
    Account* next;
};
Account* head = nullptr;

void createAccount() {
    Account* newAcc = new Account;
    cout << "Enter Account Number: ";
    cin >> newAcc->accNo;

    // Check if account already exists
    Account* temp = head;
    int found = 0;
    while (temp) {
        if (temp->accNo == newAcc->accNo) {
            found = 1;
            break;
        }
        temp = temp->next;
    }

    if (found == 1) {
        cout << "Account number already exists.\n";
        delete newAcc;
        return;
    }

    cout << "Enter Name (no spaces): ";
    cin >> newAcc->name;

    cout << "Enter Balance: ";
    cin >> newAcc->balance;

    newAcc->next = head;
    head = newAcc;
    cout << "Account created!\n";
}

void displayAccounts() {
    Account* temp = head;
    if (temp == nullptr) {
        cout << "No accounts.\n";
        return;
    }

    while (temp) {
        cout << "\nAcc No: " << temp->accNo
             << "\nName: " << temp->name
             << "\nBalance: " << temp->balance << "\n";
        temp = temp->next;
    }
}

void deposit() {
    int no;
    float amt;
    cout << "Enter Account No: ";
    cin >> no;

    Account* temp = head;
    int found = 0;
    while (temp) {
        if (temp->accNo == no) {
            found = 1;
            break;
        }
        temp = temp->next;
    }
    if (found == 1) {
        cout << "Enter amount to deposit: ";
        cin >> amt;
        temp->balance += amt;
        cout << "Deposited. New Balance: " << temp->balance << "\n";
    } else {
        cout << "Account not found.\n";
    }
}

void withdraw() {
    int no;
    float amt;
    cout << "Enter Account No: ";
    cin >> no;
    Account* temp = head;
    int found = 0;
    while (temp) {
        if (temp->accNo == no) {
            found = 1;
            break;
        }
        temp = temp->next;
    }
    if (found == 1) {
        cout << "Enter amount to withdraw: ";
        cin >> amt;
        if (amt > temp->balance) {
            cout << "Insufficient balance.\n";
        } else {
            temp->balance -= amt;
            cout << "Withdrawn. New Balance: " << temp->balance << "\n";
        }
    } else {
        cout << "Account not found.\n";
    }
}
void searchAccount() {
    int no;
    cout << "Enter Account No: ";
    cin >> no;

    Account* temp = head;
    int found = 0;
    while (temp) {
        if (temp->accNo == no) {
            found = 1;
            break;
        }
        temp = temp->next;
    }

    if (found == 1) {
        cout << "Found:\nName: " << temp->name
             << "\nBalance: " << temp->balance << "\n";
    } else {
        cout << "Account not found.\n";
    }
}

void deleteAccount() {
    int no;
    cout << "Enter Account No to delete: ";
    cin >> no;

    Account* temp = head;
    Account* prev = nullptr;
    int found = 0;

    while (temp) {
        if (temp->accNo == no) {
            found = 1;
            break;
        }
        prev = temp;
        temp = temp->next;
    }

    if (found == 1) {
        if (prev)
            prev->next = temp->next;
        else
            head = temp->next;
        delete temp;
        cout << "Account deleted.\n";
    } else {
        cout << "Account not found.\n";
    }
}
void freeAllAccounts() {
    Account* temp;
    while (head) {
        temp = head;
        head = head->next;
        delete temp;
    }
}
int login() {
    string username, password;
    int attempts = 3;

    while (attempts > 0) {
        cout << "=== Login ===\n";
        cout << "Username: ";
        cin >> username;
        cout << "Password: ";
        cin >> password;

        if (username == "admin" && password == "pass123") {
            cout << "Login successful!\n";
            return 1;
        } else {
            attempts--;
            cout << "Invalid Password. Attempts left: " << attempts << "\n";
        }
    }

    cout << "Too many failed attempts. Exiting...\n";
    return 0;
}

int main() {
    if (login() == 0)
        return 0;

    int choice;
    while (true) {
        cout << "\n1.Create 2.Display 3.Deposit 4.Withdraw 5.Search 6.Delete 7.Exit\nChoose: ";
        cin >> choice;
        if (choice == 1)
            createAccount();
        else if (choice == 2)
            displayAccounts();
        else if (choice == 3)
            deposit();
        else if (choice == 4)
            withdraw();
        else if (choice == 5)
            searchAccount();
        else if (choice == 6)
            deleteAccount();
        else if (choice == 7) {
            freeAllAccounts();
            cout << "Exiting...\n";
            break;
        } else
            cout << "Invalid choice.\n";
    }
    return 0;
}