#include <iostream>
#include <string>
#include <limits>
#include <iomanip>

using namespace std;

// ==========================================
// SIMPLE ATM SIMULATOR - C++ CONSOLE PROJECT
// Team:
// - Malak Yasser
// - Menna Allah Atef
// - Manar Saeed
// - Malak Mohamed
// - Mayar Mamdouh
// ==========================================

const double DAILY_WITHDRAW_LIMIT = 5000.0;
const int MAX_TRANSACTIONS = 50;

// Helper function to read a valid positive double with input validation
double readPositiveAmount(const string& prompt) {
    double amount;
    while (true) {
        cout << prompt;
        if (cin >> amount) {
            if (amount > 0) {
                return amount;
            }
            else {
                cout << "Invalid input! Amount must be greater than 0.\n";
            }
        }
        else {
            cout << "Invalid input! Please enter a numeric value.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

// Helper function to read a valid menu choice (1 to 5)
int readMenuChoice() {
    int choice;
    while (true) {
        cout << "\nEnter your choice (1-5): ";
        if (cin >> choice) {
            if (choice >= 1 && choice <= 5) {
                return choice;
            }
            else {
                cout << "Invalid choice! Please select a number between 1 and 5.\n";
            }
        }
        else {
            cout << "Invalid input! Please enter a valid number (1-5).\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

void displayMenu() {
    cout << "\n============================================\n";
    cout << "             SIMPLE ATM SIMULATOR\n";
    cout << "============================================\n";
    cout << "1. Check Balance\n";
    cout << "2. Deposit Money\n";
    cout << "3. Withdraw Money\n";
    cout << "4. View Transaction History\n";
    cout << "5. Exit\n";
    cout << "============================================\n";
}

int main() {
    double balance = 2500.0;
    double withdrawnToday = 0.0;
    int transactionCount = 0;
    string history[MAX_TRANSACTIONS];

    cout << "============================================\n";
    cout << "   WELCOME TO SIMPLE ATM SIMULATOR SYSTEM   \n";
    cout << "============================================\n";
    cout << fixed << setprecision(2);

    int choice;
        displayMenu();
    do {
        choice = readMenuChoice();

        switch (choice) {
        case 1: {
            cout << "\n--- Account Balance ---\n";
            cout << "Current Balance        : $" << balance << "\n";
            cout << "Remaining Daily Limit  : $" << (DAILY_WITHDRAW_LIMIT - withdrawnToday) << "\n";
            cout << "Status                 : " << (balance >= 500.0 ? "Healthy Balance" : "Low Balance Warning") << "\n";
            break ;
        }

        case 2: {
            double depositAmt = readPositiveAmount("\nEnter deposit amount ($): ");
            balance += depositAmt;

            if (transactionCount < MAX_TRANSACTIONS) {
                history[transactionCount] = "Deposit  : +$" + to_string((int)depositAmt);
                transactionCount++;
            }

            cout << "Deposit successful! New Balance: $" << balance << "\n";
            break;
        }

        case 3: {
            double withdrawAmt = readPositiveAmount("\nEnter withdrawal amount ($): ");

            // Condition with logical AND (&&) and nested if
            if (withdrawAmt <= balance && (withdrawnToday + withdrawAmt) <= DAILY_WITHDRAW_LIMIT) {
                balance -= withdrawAmt;
                withdrawnToday += withdrawAmt;

                if (transactionCount < MAX_TRANSACTIONS) {
                    history[transactionCount] = "Withdraw : -$" + to_string((int)withdrawAmt);
                    transactionCount++;
                }

                cout << "Withdrawal successful! Please take your cash.\n";
                cout << "Updated Balance: $" << balance << "\n";

                if (balance < 200.0) {
                    cout << "Notice: Your balance is now below $200.00.\n";
                }
            }
            else if (withdrawAmt > balance) {
                cout << "Transaction declined: Insufficient balance (Available: $" << balance << ").\n";
            }
            else {
                cout << "Transaction declined: Exceeds daily limit ($" << DAILY_WITHDRAW_LIMIT << ").\n";
            }
            break;
        }

        case 4: {
            cout << "\n--- Transaction History (" << transactionCount << ") ---\n";
            if (transactionCount == 0) {
                cout << "No transactions performed yet.\n";
            }
            else {
                for (int i = 0; i < transactionCount; i++) {
                    cout << (i + 1) << ". " << history[i] << "\n";
                }
            }
            break;
        }

        case 5: {
            double netChange = balance - 2500.0;
            cout << "\n============================================\n";
            cout << "            SESSION SUMMARY\n";
            cout << "============================================\n";
            cout << "Final Balance      : $" << balance << "\n";
            cout << "Net Change         : " << (netChange >= 0 ? "+$" : "-$")
                << (netChange >= 0 ? netChange : -netChange) << "\n";
            cout << "Total Transactions : " << transactionCount << "\n";
            cout << "Thank you for using Simple ATM Simulator!\n";
            break;
        }

        default: {
            cout << "Unexpected option. Please try again.\n";
            break;
        }
        }
    } while (choice != 5);

    return 0;
}