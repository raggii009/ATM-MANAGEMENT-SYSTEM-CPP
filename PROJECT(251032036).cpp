#include <iostream>
#include <string>
using namespace std;


template <typename T>
T safeInput(string msg)
{
    T value;
    cout << msg;
    cin >> value;
    if (cin.fail())
    {
        cin.clear();
        cin.ignore(1000, '\n');
        throw runtime_error("Invalid input!");
    }
    return value;
}


class TransactionNode
{
public:
    string type;
    double amount;
    TransactionNode* next;

    TransactionNode(string t, double a)
    {
        type = t;
        amount = a;
        next = NULL;
    }
};

class TransactionHistory
{
private:
    TransactionNode* head;

public:
    TransactionHistory()
    {
        head = NULL;
    }

    void addTransaction(string type, double amount)
    {
        TransactionNode* newNode = new TransactionNode(type, amount);
        newNode->next = head;
        head = newNode;
    }

    void displayHistory()
    {
        TransactionNode* temp = head;
        cout << "\n===== Transaction History =====\n";
        if (!temp)
        {
            cout << "No transactions yet.\n";
            return;
        }
        while (temp != NULL)
        {
            cout << temp->type << " : ₹" << temp->amount << endl;
            temp = temp->next;
        }
    }
};


class Account
{
protected:
    string accountHolder;
    int pin;
    double balance;

public:
    Account(string name, int p, double bal)
    {
        accountHolder = name;
        pin = p;
        balance = bal;
    }

    virtual void showMenu() = 0;
};


class ATM : public Account
{
private:
    TransactionHistory history;

public:
    ATM(string name, int p, double bal) : Account(name, p, bal) {}

    bool authenticate()
    {
        int enteredPin;
        cout << "\nInsert Card...\n";
        enteredPin = safeInput<int>("Enter your PIN: ");

        if (enteredPin == pin)
        {
            cout << "\nAuthentication Successful!\n";
            return true;
        }
        else
        {
            cout << "\nIncorrect PIN!\n";
            return false;
        }
    }

    void checkBalance()
    {
        cout << "\nYour Current Balance: ₹" << balance << endl;
    }

    void deposit()
    {
        try
        {
            double amount = safeInput<double>("Enter amount to deposit: ");
            if (amount <= 0)
                throw runtime_error("Invalid deposit amount!");

            balance += amount;
            history.addTransaction("Deposit", amount);

            cout << "Amount Deposited Successfully!\n";
        }
        catch (exception &e)
        {
            cout << "Error: " << e.what() << endl;
        }
    }

    void withdraw()
    {
        try
        {
            double amount = safeInput<double>("Enter amount to withdraw: ");

            if (amount <= 0)
                throw runtime_error("Invalid withdrawal amount!");

            if (amount > balance)
                throw runtime_error("Insufficient Balance!");

            balance -= amount;
            history.addTransaction("Withdraw", amount);

            cout << "Please collect your cash...\n";
        }
        catch (exception &e)
        {
            cout << "Error: " << e.what() << endl;
        }
    }

    void showMenu()
    {
        int choice;

        do
        {
            cout << "\n==============================";
            cout << "\n        ATM MACHINE";
            cout << "\n==============================\n";
            cout << "1. Check Balance\n";
            cout << "2. Deposit Cash\n";
            cout << "3. Withdraw Cash\n";
            cout << "4. Transaction History\n";
            cout << "5. Exit\n";

            try
            {
                choice = safeInput<int>("Enter your choice: ");

                switch (choice)
                {
                case 1:
                    checkBalance();
                    break;
                case 2:
                    deposit();
                    break;
                case 3:
                    withdraw();
                    break;
                case 4:
                    history.displayHistory();
                    break;
                case 5:
                    cout << "\nThank you for using ATM!\n";
                    break;
                default:
                    cout << "Invalid choice!\n";
                }
            }
            catch (exception &e)
            {
                cout << "Error: " << e.what() << endl;
            }

        }
        while (choice != 5);
    }
};


int main()
{
    cout << "=====================================\n";
    cout << "        WELCOME TO ATM SYSTEM\n";
    cout << "=====================================\n";

    // Sample user
    ATM user("Raghav", 1234, 5000);

    if (user.authenticate())
    {
        user.showMenu();
    }
    else
    {
        cout << "Card Blocked! Try Again Later.\n";
    }

    return 0;
}
