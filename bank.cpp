#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

class BankAccount
{
private:
    int accountNumber;
    char name[50];
    float balance;

public:
    void createAccount();
    void displayAccount();
    void deposit();
    void withdraw();
    int getAccountNumber();
};

void BankAccount::createAccount()
{
    cout << "\nEnter Account Number: ";
    cin >> accountNumber;

    cin.ignore();

    cout << "Enter Customer Name: ";
    cin.getline(name, 50);

    cout << "Enter Initial Balance: ";
    cin >> balance;
}

void BankAccount::displayAccount()
{
    cout << "\nAccount Number : " << accountNumber;
    cout << "\nCustomer Name  : " << name;
    cout << "\nBalance        : " << balance << endl;
}

void BankAccount::deposit()
{
    float amount;

    cout << "\nEnter Amount to Deposit: ";
    cin >> amount;

    balance += amount;

    cout << "\nAmount Deposited Successfully!";
}

void BankAccount::withdraw()
{
    float amount;

    cout << "\nEnter Amount to Withdraw: ";
    cin >> amount;

    if (amount > balance)
    {
        cout << "\nInsufficient Balance!";
    }
    else
    {
        balance -= amount;
        cout << "\nWithdrawal Successful!";
    }
}

int BankAccount::getAccountNumber()
{
    return accountNumber;
}

// Create Account
void addAccount()
{
    BankAccount b;

    ofstream file("bank.dat", ios::binary | ios::app);

    b.createAccount();

    file.write((char*)&b, sizeof(b));

    file.close();

    cout << "\nAccount Created Successfully!\n";
}

// Display All Accounts
void displayAccounts()
{
    BankAccount b;

    ifstream file("bank.dat", ios::binary);

    while (file.read((char*)&b, sizeof(b)))
    {
        b.displayAccount();
        cout << "-----------------------------\n";
    }

    file.close();
}

// Deposit Money
void depositMoney()
{
    int accNo;
    bool found = false;

    BankAccount b;

    fstream file("bank.dat", ios::binary | ios::in | ios::out);

    cout << "\nEnter Account Number: ";
    cin >> accNo;

    while (file.read((char*)&b, sizeof(b)))
    {
        if (b.getAccountNumber() == accNo)
        {
            b.deposit();

            int pos = (-1) * sizeof(b);

            file.seekp(pos, ios::cur);

            file.write((char*)&b, sizeof(b));

            found = true;

            break;
        }
    }

    if (!found)
    {
        cout << "\nAccount Not Found!";
    }

    file.close();
}

// Withdraw Money
void withdrawMoney()
{
    int accNo;
    bool found = false;

    BankAccount b;

    fstream file("bank.dat", ios::binary | ios::in | ios::out);

    cout << "\nEnter Account Number: ";
    cin >> accNo;

    while (file.read((char*)&b, sizeof(b)))
    {
        if (b.getAccountNumber() == accNo)
        {
            b.withdraw();

            int pos = (-1) * sizeof(b);

            file.seekp(pos, ios::cur);

            file.write((char*)&b, sizeof(b));

            found = true;

            break;
        }
    }

    if (!found)
    {
        cout << "\nAccount Not Found!";
    }

    file.close();
}

// Search Account
void searchAccount()
{
    int accNo;
    bool found = false;

    BankAccount b;

    ifstream file("bank.dat", ios::binary);

    cout << "\nEnter Account Number: ";
    cin >> accNo;

    while (file.read((char*)&b, sizeof(b)))
    {
        if (b.getAccountNumber() == accNo)
        {
            cout << "\nAccount Found!\n";
            b.displayAccount();

            found = true;
            break;
        }
    }

    if (!found)
    {
        cout << "\nAccount Not Found!";
    }

    file.close();
}

// Main Function
int main()
{
    int choice;

    do
    {
        cout << "\n========== Bank Management System ==========\n";

        cout << "1. Create Account\n";
        cout << "2. Display All Accounts\n";
        cout << "3. Deposit Money\n";
        cout << "4. Withdraw Money\n";
        cout << "5. Search Account\n";
        cout << "6. Exit\n";

        cout << "\nEnter Your Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            addAccount();
            break;

        case 2:
            displayAccounts();
            break;

        case 3:
            depositMoney();
            break;

        case 4:
            withdrawMoney();
            break;

        case 5:
            searchAccount();
            break;

        case 6:
            cout << "\nThank You!\n";
            break;

        default:
            cout << "\nInvalid Choice!";
        }

    } while (choice != 6);

    return 0;
}