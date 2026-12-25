# Personal Finance Manager

An individual first-year university project in C++, completed between February and April 2025. It is a menu-driven program for recording income and spending and seeing where the money goes.

## Problem
Keeping track of day-to-day spending can feel overwhelming. I wanted a simple tool, aimed at students like me, that records transactions and shows the balance.

## Data
Transactions are saved in `finance_data.csv`, with a date, type (income or expense), category and amount. The six included are made-up examples for testing.

## Approach
- Used a `Transaction` struct for each record and a `FinanceTracker` class for the main logic
- Stored transactions in a vector, and used a map to total spending by category
- Loaded the CSV when the program starts, and saved after every new transaction
- Checked input, so an invalid type, a negative amount or text in place of a number is asked for again
- Wrote a proposal with a flowchart, a use case diagram and planned test cases

## Results
The program can add transactions, list them, show the balance, and chart spending by category. With the sample data, the category summary looks like this:

```text
+------------------------------------------------+
|          EXPENSE SUMMARY BY CATEGORY           |
+------------------------------------------------+
| Medication     | ###############     | £ 55.00 |
| Shopping       | ####################| £ 70.00 |
+------------------------------------------------+
```

## Tech stack
C++ (standard library only), Visual Studio

## What's in this repo
- `Personal Finance Manager.cpp`: the program
- `finance_data.csv`: sample transactions
- `Personal Finance Manager.sln` and the `.vcxproj` files: the Visual Studio project
- The coursework PDF: specification, design and test cases
- The `.mp4` file: a recorded demo

## How to run
On Windows, open `Personal Finance Manager.sln` in Visual Studio and run it.

With g++:
```bash
git clone https://github.com/deb0rahhhh/Finance-Tracker.git
cd Finance-Tracker
g++ -std=c++17 -o finance "Personal Finance Manager.cpp"
./finance
```

The £ sign may not display properly on Mac or Linux.

## Limitations
- Dates are not checked, so any text is accepted.
- A category containing a comma would break the CSV format.
- Amounts are saved to six significant figures, so £12,345.67 is stored as 12345.7.
- Transactions can't be edited or deleted from the menu.
