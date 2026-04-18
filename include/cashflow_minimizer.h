#pragma once
using namespace std;

#include <string>
#include <vector>

struct Transaction {
    string payer;
    string receiver;
    double amount = 0.0;
};

struct Bank {
    string name;
    vector<string> paymentMethods;
    double netAmount = 0.0;
};

struct Settlement {
    string payer;
    string receiver;
    string paymentMethod;
    double amount = 0.0;
};

vector<Bank> buildBankList(istream& source);
vector<Transaction> buildTransactionList(istream& source);
vector<Settlement> minimizeCashFlow(vector<Bank>& banks, const vector<Transaction>& transactions);
string formatSettlement(const Settlement& settlement);
string formatBalance(const Bank& bank);
