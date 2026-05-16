#include <iostream>
#include <fstream>
using namespace std;

class Account {
private:
    int accNo;
    char name[50];
    float balance;

public:
    void createAccount() {
        cout << "Enter Account Number: ";
        cin >> accNo;

        cout << "Enter Name: ";
        cin.ignore();                  // Fix buffer issue
        cin.getline(name, 50);         // Accept full name

        cout << "Enter Initial Balance: ";
        cin >> balance;
    }

    void showAccount() const {
        cout << "\nAccount No: " << accNo;
        cout << "\nName: " << name;
        cout << "\nBalance: " << balance << endl;
    }

    int getAccNo() const {
        return accNo;
    }

    void deposit(float amt) {
        balance += amt;
    }

    void withdraw(float amt) {
        if (amt <= balance)
            balance -= amt;
        else
            cout << "Insufficient balance!" << endl;
    }
};

// Create Account
void writeAccount() {
    Account ac;
    ofstream outFile("bank.dat", ios::binary | ios::app);

    if (!outFile) {
        cout << "Error opening file!\n";
        return;
    }

    ac.createAccount();
    outFile.write(reinterpret_cast<char*>(&ac), sizeof(ac));
    outFile.close();
}

// Display Account
void displayAccount(int num) {
    Account ac;
    ifstream inFile("bank.dat", ios::binary);

    if (!inFile) {
        cout << "File not found!\n";
        return;
    }

    bool found = false;
    while (inFile.read(reinterpret_cast<char*>(&ac), sizeof(ac))) {
        if (ac.getAccNo() == num) {
            ac.showAccount();
            found = true;
        }
    }

    if (!found)
        cout << "Account not found!" << endl;

    inFile.close();
}

// Deposit / Withdraw
void modifyAccount(int num, int option) {
    Account ac;
    fstream file("bank.dat", ios::binary | ios::in | ios::out);

    if (!file) {
        cout << "File not found!\n";
        return;
    }

    bool found = false;
    while (file.read(reinterpret_cast<char*>(&ac), sizeof(ac))) {
        if (ac.getAccNo() == num) {
            ac.showAccount();

            float amt;
            cout << "\nEnter amount: ";
            cin >> amt;

            if (option == 1)
                ac.deposit(amt);
            else
                ac.withdraw(amt);

            int pos = (-1) * sizeof(ac);
            file.seekp(pos, ios::cur);
            file.write(reinterpret_cast<char*>(&ac), sizeof(ac));

            cout << "Transaction successful!\n";
            found = true;
        }
    }

    if (!found)
        cout << "Account not found!" << endl;

    file.close();
}

// Main Menu
int main() {
    int choice, accNo;

    do {
        cout << "\n--- BANK MANAGEMENT SYSTEM ---\n";
        cout << "1. Create Account\n";
        cout << "2. Deposit\n";
        cout << "3. Withdraw\n";
        cout << "4. Balance Enquiry\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                writeAccount();
                break;

            case 2:
                cout << "Enter Account Number: ";
                cin >> accNo;
                modifyAccount(accNo, 1);
                break;

            case 3:
                cout << "Enter Account Number: ";
                cin >> accNo;
                modifyAccount(accNo, 2);
                break;

            case 4:
                cout << "Enter Account Number: ";
                cin >> accNo;
                displayAccount(accNo);
                break;

            case 5:
                cout << "Exiting...\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 5);

    return 0;
}
