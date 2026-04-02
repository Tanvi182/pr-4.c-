#include<iostream>
using namespace std;

// 🔹 Base Class
class BankAccount {
protected:
    int accountNumber;
    string accountHolderName;
    double balance;

public:
    

    // Deposit
    void deposit(double amount) {
        balance += amount;
        cout << "Amount Deposited!\n";
    }

    // Withdraw
    virtual void withdraw(double amount) {
        if (amount <= balance) {
            balance -= amount;
            cout << "Withdraw Successful!\n";
        } else {
            cout << "Insufficient Balance!\n";
        }
    }
    // Input Function
    virtual void createAccount() {
        cout << "Enter Account Number: ";
        cin >> accountNumber;
        cout << "Enter Account Holder Name: ";
        cin >> accountHolderName;
        cout << "Enter Balance: ";
        cin >> balance;
    }
    // Display
    virtual void displayAccountInfo() {
        cout << "\nAccount Number: " << accountNumber;
        cout << "\nName: " << accountHolderName;
        cout << "\nBalance: " << balance << endl;
    }

    // Polymorphism
    virtual void calculateInterest() {
        cout << "No Interest\n";
    }
};


// 🔹 Savings Account
class SavingsAccount : public BankAccount {
    double interestRate;

public:
    void createAccount() {
        BankAccount::createAccount();
        cout << "Enter Interest Rate: ";
        cin >> interestRate;
    }

    void calculateInterest() {
        double interest = balance * interestRate / 100;
        cout << "Savings Interest: " << interest << endl;
    }

    void displayAccountInfo() {
        cout << "\n--- Savings Account ---";
        BankAccount::displayAccountInfo();
    }
};


// 🔹 Checking Account
class CheckingAccount : public BankAccount {
    double overdraftLimit;

public:
    void createAccount() {
        BankAccount::createAccount();
        cout << "Enter Overdraft Limit: ";
        cin >> overdraftLimit;
    }

    void withdraw(double amount) {
        if (amount <= balance + overdraftLimit) {
            balance -= amount;
            cout << "Withdraw Successful (Overdraft Allowed)\n";
        } else {
            cout << "Overdraft Limit Exceeded!\n";
        }
    }

    void displayAccountInfo() {
        cout << "\n--- Checking Account ---";
        BankAccount::displayAccountInfo();
        cout << "\nOverdraft Limit: " << overdraftLimit << endl;
    }
};


// 🔹 Fixed Deposit Account
class FixedDepositAccount : public BankAccount {
    int term;
    double rate;

public:
    void createAccount() {
        BankAccount::createAccount();
        cout << "Enter Term (months): ";
        cin >> term;
        cout << "Enter Interest Rate: ";
        cin >> rate;
    }

    void calculateInterest() {
        double interest = (balance * rate * term) / (12 * 100);
        cout << "FD Interest: " << interest << endl;
    }

    void displayAccountInfo() {
        cout << "\n--- Fixed Deposit Account ---";
        BankAccount::displayAccountInfo();
        cout << "\nTerm: " << term << " months";
        cout << "\nRate: " << rate << "%" << endl;
    }
};



// 🔹 MAIN FUNCTION
int main() {
    BankAccount* accounts[10]; // store multiple accounts
    int count = 0;

    int choice, type;
    double amount;

    do {
        cout << "\n\n===== BANK SYSTEM =====";
        cout << "\n1. Create Account";
        cout << "\n2. Display All Accounts";
        cout << "\n3. Deposit";
        cout << "\n4. Withdraw";
        cout << "\n5. Calculate Interest";
        cout << "\n6. Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        switch(choice) {

        case 1:
            cout << "\nSelect Account Type:";
            cout << "\n1. Savings\n2. Checking\n3. Fixed Deposit\nChoice: ";
            cin >> type;

            if (type == 1)
                accounts[count] = new SavingsAccount();
            else if (type == 2)
                accounts[count] = new CheckingAccount();
            else
                accounts[count] = new FixedDepositAccount();

            accounts[count]->createAccount();
            count++;
            break;


        case 2:
            for (int i = 0; i < count; i++) {
                accounts[i]->displayAccountInfo();
            }
            break;


        case 3:
            cout << "Enter Account Index (0-" << count-1 << "): ";
            cin >> type;
            cout << "Enter Amount: ";
            cin >> amount;
            accounts[type]->deposit(amount);
            break;


        case 4:
            cout << "Enter Account Index (0-" << count-1 << "): ";
            cin >> type;
            cout << "Enter Amount: ";
            cin >> amount;
            accounts[type]->withdraw(amount);
            break;


        case 5:
            cout << "Enter Account Index (0-" << count-1 << "): ";
            cin >> type;
            accounts[type]->calculateInterest();
            break;


        case 6:
            cout << "Exiting...\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while(choice != 6);

    return 0;
}