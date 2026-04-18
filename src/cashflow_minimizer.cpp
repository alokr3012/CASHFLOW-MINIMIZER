#include <bits/stdc++.h>
#include "../include/cashflow_minimizer.h"
using namespace std;

static string findCommonPaymentMethod(const Bank& a, const Bank& b) {
    unordered_set<string> methods(a.paymentMethods.begin(), a.paymentMethods.end());
    for (const auto& method : b.paymentMethods) {
        if (methods.count(method)) {
            return method;
        }
    }
    return "";
}

static int findWorldBank(const vector<Bank>& banks) {
    for (int i = 0; i < int(banks.size()); ++i) {
        string lowerName = banks[i].name;
        transform(lowerName.begin(), lowerName.end(), lowerName.begin(), ::tolower);
        if (lowerName.find("world") != string::npos) {
            return i;
        }
    }
    return -1;
}

vector<Bank> buildBankList(istream& source) {
    int numBanks = 0;
    source >> numBanks;

    vector<Bank> banks(numBanks);

    for (int i = 0; i < numBanks; ++i) {
        Bank bank;
        int numMethods = 0;
        source >> bank.name >> numMethods;
        bank.paymentMethods.resize(numMethods);
        for (int j = 0; j < numMethods; ++j) {
            string method;
            source >> method;
            bank.paymentMethods[j] = method;
        }
        banks[i] = move(bank);
    }

    return banks;
}

vector<Transaction> buildTransactionList(istream& source) {
    int numTransactions = 0;
    source >> numTransactions;

    vector<Transaction> transactions(numTransactions);

    for (int i = 0; i < numTransactions; ++i) {
        Transaction transaction;
        source >> transaction.payer >> transaction.receiver >> transaction.amount;
        transactions[i] = move(transaction);
    }

    return transactions;
}

vector<Settlement> minimizeCashFlow(vector<Bank>& banks, const vector<Transaction>& transactions) {
    unordered_map<string, int> bankIndex;
    for (int i = 0; i < int(banks.size()); ++i) {
        bankIndex[banks[i].name] = i;
        banks[i].netAmount = 0.0;
    }

    for (const auto& transaction : transactions) {
        auto payerIt = bankIndex.find(transaction.payer);
        auto receiverIt = bankIndex.find(transaction.receiver);
        if (payerIt == bankIndex.end() || receiverIt == bankIndex.end()) {
            continue;
        }

        banks[payerIt->second].netAmount -= transaction.amount;
        banks[receiverIt->second].netAmount += transaction.amount;
    }

    vector<int> debtors;
    vector<int> creditors;
    for (int i = 0; i < int(banks.size()); ++i) {
        if (banks[i].netAmount < -numeric_limits<double>::epsilon()) {
            debtors.push_back(i);
        } else if (banks[i].netAmount > numeric_limits<double>::epsilon()) {
            creditors.push_back(i);
        }
    }

    sort(debtors.begin(), debtors.end(), [&](int lhs, int rhs) {
        return banks[lhs].netAmount < banks[rhs].netAmount;
    });
    sort(creditors.begin(), creditors.end(), [&](int lhs, int rhs) {
        return banks[lhs].netAmount > banks[rhs].netAmount;
    });

    vector<Settlement> settlements;
    int worldIndex = findWorldBank(banks);

    int debtorPos = 0;
    int creditorPos = 0;
    while (debtorPos < int(debtors.size()) && creditorPos < int(creditors.size())) {
        int debtorIndex = debtors[debtorPos];
        int creditorIndex = creditors[creditorPos];
        double transactionAmount = min(-banks[debtorIndex].netAmount, banks[creditorIndex].netAmount);

        string method = findCommonPaymentMethod(banks[debtorIndex], banks[creditorIndex]);
        if (!method.empty()) {
            settlements.push_back({banks[debtorIndex].name, banks[creditorIndex].name, method, transactionAmount});
        } else if (worldIndex != -1 && worldIndex != debtorIndex && worldIndex != creditorIndex) {
            string toWorld = findCommonPaymentMethod(banks[debtorIndex], banks[worldIndex]);
            string fromWorld = findCommonPaymentMethod(banks[worldIndex], banks[creditorIndex]);

            string toWorldMethod = !toWorld.empty() ? toWorld : "intermediary";
            string fromWorldMethod = !fromWorld.empty() ? fromWorld : "intermediary";

            settlements.push_back({banks[debtorIndex].name, banks[worldIndex].name, toWorldMethod, transactionAmount});
            settlements.push_back({banks[worldIndex].name, banks[creditorIndex].name, fromWorldMethod, transactionAmount});
        } else {
            settlements.push_back({banks[debtorIndex].name, banks[creditorIndex].name, "mixed", transactionAmount});
        }

        banks[debtorIndex].netAmount += transactionAmount;
        banks[creditorIndex].netAmount -= transactionAmount;

        if (fabs(banks[debtorIndex].netAmount) < 1e-9) {
            ++debtorPos;
        }
        if (fabs(banks[creditorIndex].netAmount) < 1e-9) {
            ++creditorPos;
        }
    }

    return settlements;
}

string formatSettlement(const Settlement& settlement) {
    ostringstream buffer;
    buffer << settlement.payer << " pays " << settlement.receiver << " Rs " << fixed << setprecision(2)
           << settlement.amount << " via " << settlement.paymentMethod;
    return buffer.str();
}

string formatBalance(const Bank& bank) {
    ostringstream buffer;
    buffer << bank.name << ": " << fixed << setprecision(2) << bank.netAmount;
    return buffer.str();
}
