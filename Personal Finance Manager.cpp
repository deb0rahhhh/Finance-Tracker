#include <iostream>
#include <vector> // gives program access to vector container class
#include <string>
#include <fstream> // for file loading, saving
#include <iomanip> // for ASCII based menu graphics
#include <sstream> // string parsing and formatting, file loading
#include <map> // to store and summarise total expenses per category

using namespace std;

const int BOX_WIDTH = 50;

class Display { // to display ASCII styled text and borders in the menu interface
public:
    static void lines(int width) {
        cout << '+' << string(width - 2, '-') << '+' << endl;
    } // this draws a horizontal line to separate the elements in the menu

    static void text(const string& text, int width) {
        int padding = (width - 2 - text.length()) / 2;
        cout << "|" << string(padding, ' ') << text << string(width - 2 - padding - text.length(), ' ') << "|" << endl;
    } // this centers and displays the text within the bordered line
};

struct Transaction { // plain container that only stores basic values of the transaction
    string date; // Format: DD-MM-YYYY
    string type; // "Income/Expense"
    string category; // Category of the transaction i.e Food, Salary
    double amount; // Amount of the transaction in 3
};
// thos manages all transactions : logging in, viewing, summarising, saving and loading financial data from a file
class FinanceTracker {
private:
    vector<Transaction> transactions; // this stores all user-entered transactions

public:
    void addTransaction() { //function to log/ add transactions
        Transaction t;
        cout << "Enter date (DD-MM-YYYY): ";
        getline(cin, t.date);

        do {
            cout << "Enter type (Income/Expense): ";
            getline(cin, t.type);
        } while (t.type != "Income" && t.type != "Expense");

        cout << "Enter category: ";
        getline(cin, t.category);

        cout << "Enter amount: ";
        while (!(cin >> t.amount) || t.amount < 0) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid amount. Please enter a positive number: ";
        }
        cin.ignore(); // flush newline

        transactions.push_back(t);
        saveToFile("finance_data.csv");
        cout << "Transaction added successfully.\n";
    }

    // function to view past recorded transactions
    void viewTransactions() const {
        if (transactions.empty()) {
            cout << "No transactions recorded yet.\n";
            return;
        }
        // ASCII Graphics display
        Display::lines(BOX_WIDTH);
        Display::text("TRANSACTIONS", BOX_WIDTH);
        Display::lines(BOX_WIDTH);
        cout << left << setw(12) << "Date" << setw(10) << "Type" << setw(15) << "Category" << setw(10) << "Amount" << endl;
        Display::lines(BOX_WIDTH);
        for (const auto& t : transactions) {
            cout << left << setw(12) << t.date << setw(10) << t.type << setw(15) << t.category << "£" << fixed << setprecision(2) << t.amount << endl;
        }
        Display::lines(BOX_WIDTH);
    }

    //function to view balance of the tracker, calculates and displays total income, expenses and remaining balance
    void viewBalance() const {
        double income = 0.0, expense = 0.0;
        for (const auto& t : transactions) {
            if (t.type == "Income") income += t.amount;
            else if (t.type == "Expense") expense += t.amount;
        }
        //ASCII graphics
        Display::lines(BOX_WIDTH);
        Display::text("BALANCE SUMMARY", BOX_WIDTH);
        Display::lines(BOX_WIDTH);
        cout << "Total Income:  £" << setw(8) << fixed << setprecision(2) << income << endl;
        cout << "Total Expense: £" << setw(8) << expense << endl;
        cout << "Remaining:     £" << setw(8) << (income - expense) << endl;
        Display::lines(BOX_WIDTH);
    }

    // function to save transactions to a CSV file
    void saveToFile(const string& filename) const {
        ofstream outFile(filename);

        if (!outFile.is_open()) {
            cout << "Error: Could not save to file " << filename << endl;
            return;
        }

        for (const auto& t : transactions) {
            outFile << t.date << ',' << t.type << ',' << t.category << ',' << t.amount << '\n';
        }
    }

    // function to load all trasactions from a csv file into memory 
    void loadFromFile(const string& filename) {
        ifstream inFile(filename);

        if (!inFile.is_open()) {
            cout << "Error: Could not open file " << filename << endl;
            return;
        }

        transactions.clear();
        string line;

        while (getline(inFile, line)) {
            stringstream ss(line);
            string date, type, category, amountStr;
            getline(ss, date, ',');
            getline(ss, type, ',');
            getline(ss, category, ',');
            getline(ss, amountStr, ',');

            Transaction t;
            t.date = date;
            t.type = type;
            t.category = category;
            t.amount = stod(amountStr);
            transactions.push_back(t);
        }
    }

    // displays a summary of expenses by category using a simple text based bar chart
    void viewCategorySummary() const {
        if (transactions.empty()) {
            cout << "No transactions recorded yet.\n";
            return;
        }

        map<string, double> categoryTotals;
        double maxAmount = 0;

        for (const auto& t : transactions) {
            if (t.type == "Expense") {
                categoryTotals[t.category] += t.amount;
                if (categoryTotals[t.category] > maxAmount) {
                    maxAmount = categoryTotals[t.category];
                }
            }
        }
        // input validation
        if (categoryTotals.empty()) {
            cout << "No expense transactions to summarise.\n";
            return;
        }

        //ASCII graphics
        Display::lines(BOX_WIDTH);
        Display::text("EXPENSE SUMMARY BY CATEGORY", BOX_WIDTH);
        Display::lines(BOX_WIDTH);

        for (const auto& pair : categoryTotals) {
            string bar = "";
            int barLength = static_cast<int>((pair.second / maxAmount) * 20);
            for (int i = 0; i < barLength; ++i) bar += "#";

            cout << "| " << left << setw(15) << pair.first
                << "| " << setw(20) << bar
                << "| £ " << fixed << setprecision(2) << pair.second << " |\n";
        }

        Display::lines(BOX_WIDTH);
    }
};
// function to display menu
void displayMenu() {
    FinanceTracker tracker;
    tracker.loadFromFile("finance_data.csv");

    int choice; // to display the interactive menu interface
    do {
        Display::lines(BOX_WIDTH);
        Display::text("EXPENSE TRACKER", BOX_WIDTH);
        Display::lines(BOX_WIDTH);
        Display::text("1. Add Transaction", BOX_WIDTH);
        Display::text("2. View Transactions", BOX_WIDTH);
        Display::text("3. View Balance", BOX_WIDTH);
        Display::text("4. View Category Summary", BOX_WIDTH);
        Display::text("5. Exit", BOX_WIDTH);

        Display::lines(BOX_WIDTH);

        cout << "Enter your choice: ";
        while (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Please enter a number: ";
        }

        cin.ignore(); // flush newline

        switch (choice) {
        case 1: tracker.addTransaction(); break;
        case 2: tracker.viewTransactions(); break;
        case 3: tracker.viewBalance(); break;
        case 4: tracker.viewCategorySummary(); break;
        case 5: cout << "Goodbye!\n"; break;
        default: cout << "Invalid choice.\n";
        }

    } while (choice != 5);
}

int main() {
    displayMenu();
    return 0;
}

