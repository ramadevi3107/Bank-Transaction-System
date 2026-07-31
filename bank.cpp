#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

class BankAccount
{
private:
    double balance;
    vector<string> history;

public:
    BankAccount()
    {
        balance = 0;
        loadData();
    }

    void loadData()
    {
        ifstream accountFile("account.txt");
        if (accountFile)
        {
            accountFile >> balance;
        }
        accountFile.close();

        ifstream historyFile("history.txt");
        string line;

        while (getline(historyFile, line))
        {
            history.push_back(line);
        }

        historyFile.close();
    }

    void saveBalance()
    {
        ofstream accountFile("account.txt");
        accountFile << balance;
        accountFile.close();
    }

    void saveHistory()
    {
        ofstream historyFile("history.txt");

        for (string record : history)
        {
            historyFile << record << endl;
        }

        historyFile.close();
    }

    void deposit()
    {
        double amount;

        cout << "\nEnter Deposit Amount: ";
        cin >> amount;

        if (amount <= 0)
        {
            cout << "Invalid Amount!\n";
            return;
        }

        balance += amount;

        history.push_back("Deposited: " + to_string(amount));

        saveBalance();
        saveHistory();

        cout << "\nDeposit Successful!\n";
        cout << "Current Balance: " << balance << endl;
    }

    void withdraw()
    {
        double amount;

        cout << "\nEnter Withdraw Amount: ";
        cin >> amount;

        if (amount <= 0)
        {
            cout << "Invalid Amount!\n";
            return;
        }

        if (amount > balance)
        {
            cout << "Insufficient Balance!\n";
            return;
        }

        balance -= amount;

        history.push_back("Withdrawn: " + to_string(amount));

        saveBalance();
        saveHistory();

        cout << "\nWithdrawal Successful!\n";
        cout << "Current Balance: " << balance << endl;
    }

    void checkBalance()
    {
        cout << "\nCurrent Balance: " << balance << endl;
    }

    void transactionHistory()
    {
        cout << "\n========== Transaction History ==========\n";

        if (history.empty())
        {
            cout << "No Transactions Found.\n";
            return;
        }

        for (string record : history)
        {
            cout << record << endl;
        }
    }
};

int main()
{
    BankAccount account;

    int choice;

    do
    {
        cout << "\n====================================";
        cout << "\n     BANK TRANSACTION SYSTEM";
        cout << "\n====================================";
        cout << "\n1. Deposit";
        cout << "\n2. Withdraw";
        cout << "\n3. Check Balance";
        cout << "\n4. Transaction History";
        cout << "\n5. Exit";

        cout << "\n\nEnter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                account.deposit();
                break;

            case 2:
                account.withdraw();
                break;

            case 3:
                account.checkBalance();
                break;

            case 4:
                account.transactionHistory();
                break;

            case 5:
                cout << "\nThank you for using the Bank Transaction System!\n";
                break;

            default:
                cout << "\nInvalid Choice! Please try again.\n";
        }

    } while (choice != 5);

    return 0;
}