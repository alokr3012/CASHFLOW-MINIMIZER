#include "../include/cashflow_minimizer.h"
#include <bits/stdc++.h>
using namespace std;

static void printHeader() {
    cout << "\n=== Cash Flow Minimizer System ===\n";
    cout << "This tool computes the smallest set of settlement payments needed to balance a group of banks.\n";
    cout << "You can provide input from a text file or enter it interactively.\n\n";
}

static void printInstructions() {
    cout << "Input format:\n";
    cout << "<number-of-banks>\n";
    cout << "<bank-name> <num-methods> <method-1> <method-2> ...\n";
    cout << "<number-of-transactions>\n";
    cout << "<payer-bank> <receiver-bank> <amount>\n";
    cout << "\nExample:\n";
    cout << "5\n";
    cout << "World_Bank 2 Google_Pay PayTM\n";
    cout << "Bank_B 1 Google_Pay\n";
    cout << "Bank_C 1 Google_Pay\n";
    cout << "Bank_D 1 PayTM\n";
    cout << "Bank_E 1 PayTM\n";
    cout << "4\n";
    cout << "Bank_B World_Bank 300\n";
    cout << "Bank_C World_Bank 700\n";
    cout << "Bank_D Bank_B 500\n";
    cout << "Bank_E Bank_B 500\n";
}

int main(int argc, char* argv[]) {
    printHeader();

    vector<Bank> banks;
    vector<Transaction> transactions;

    if (argc == 2) {
        ifstream inputFile(argv[1]);
        if (!inputFile) {
            cerr << "Unable to open input file: " << argv[1] << "\n";
            return 1;
        }
        banks = buildBankList(inputFile);
        transactions = buildTransactionList(inputFile);
    } else {
        printInstructions();
        banks = buildBankList(cin);
        transactions = buildTransactionList(cin);
    }

    auto settlements = minimizeCashFlow(banks, transactions);

    cout << "\nNet balances after aggregation:\n";
    for (const auto& bank : banks) {
        cout << "  " << formatBalance(bank) << "\n";
    }

    cout << "\nSettlement plan:\n";
    for (const auto& settlement : settlements) {
        cout << "  " << formatSettlement(settlement) << "\n";
    }

    cout << "\nCompleted. Use the world bank as an intermediary when direct payment methods are not shared.\n";
    return 0;
}
