#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Account {
public:
    enum Type { SAVINGS, CHECKING, CREDIT };
    int id;
    string ownerName;
    double balance;
    Type type;

    Account(int i=0, string owner="", double bal=0.0, Type t=SAVINGS) {
        id = i; ownerName = owner; balance = bal; type = t;
    }

    void deposit(double amount) {
        if(amount<=0) { cout << "dep fail\n"; return; }
        balance += amount;
        cout << "dep " << amount << " acc " << id << "\n";
    }

    bool withdraw(double amount) {
        if(amount<=0) { cout << "wd fail\n"; return false; }
        if(type==CREDIT) {
            if(balance-amount < -1000.0) { cout << "wd limit\n"; return false; }
            balance -= amount;
            cout << "wd " << amount << " acc " << id << "\n";
            return true;
        } else {
            if(balance<amount) { cout << "wd fail\n"; return false; }
            balance -= amount;
            cout << "wd " << amount << " acc " << id << "\n";
            return true;
        }
    }

    bool transfer(Account &to, double amount) {
        if(withdraw(amount)) {
            to.deposit(amount);
            cout << "tr " << amount << " " << id << "->" << to.id << "\n";
            return true;
        }
        cout << "tr fail " << id << "->" << to.id << "\n";
        return false;
    }

    void printBalance() {
        cout << "acc " << id << " " << balance << "\n";
    }
};

class Transaction {
public:
    enum Type { DEPOSIT, WITHDRAWAL, TRANSFER };
    int id;
    Type type;
    double amount;
    string timestamp;

    Transaction(int i=0, Type t=DEPOSIT, double a=0.0, string ts="") {
        id=i; type=t; amount=a; timestamp=ts;
    }

    bool operator==(const Transaction &o) const { return id==o.id; }

    Transaction operator+(const Transaction &o) const {
        if(type!=o.type) return *this;
        Transaction r; r.id=0; r.type=type; r.amount=amount+o.amount;
        r.timestamp = timestamp+"+"+o.timestamp;
        return r;
    }

    void print() const {
        string tname = (type==DEPOSIT?"DEP":(type==WITHDRAWAL?"WDL":"TRF"));
        cout << "tx " << id << " " << tname << " " << amount << "\n";
    }
};

class Customer {
public:
    int id;
    string name;
    vector<Account> accounts;

    Customer(int i=0, string n="") { id=i; name=n; }

    void addAccount(const Account &acc) {
        accounts.push_back(acc);
        cout << "acc added " << acc.id << " cust " << id << "\n";
    }

    double totalBalance() {
        double s=0;
        for(int i=0;i<accounts.size();i++) s+=accounts[i].balance;
        return s;
    }

    void printReport() {
        cout << "cust " << id << " " << name << "\n";
        for(int i=0;i<accounts.size();i++) {
            cout << "  ";
            accounts[i].printBalance();
        }
        cout << "  tot=" << totalBalance() << "\n";
    }
};

class BankSystem {
public:
    vector<Customer> customers;
    vector<Transaction> transactions;
    static int totalAccounts;

    void addCustomer(const Customer &c) {
        customers.push_back(c);
        cout << "cust added " << c.id << "\n";
    }

    void createAccountForCustomer(int custId, double initBal, Account::Type t) {
        for(int i=0;i<customers.size();i++) {
            if(customers[i].id==custId) {
                int accId = ++totalAccounts;
                Account a(accId, customers[i].name, initBal, t);
                customers[i].addAccount(a);
                cout << "acc " << accId << " cust " << custId << "\n";
                return;
            }
        }
        cout << "acc fail\n";
    }

    Account* findAccount(int accId) {
        for(int i=0;i<customers.size();i++)
            for(int j=0;j<customers[i].accounts.size();j++)
                if(customers[i].accounts[j].id==accId)
                    return &customers[i].accounts[j];
        return NULL;
    }

    void recordTransaction(const Transaction &tx) {
        transactions.push_back(tx);
        cout << "tx " << tx.id << "\n";
    }

    void printReport() {
        cout << "---Bank Report---\n";
        cout << "tot acc: " << totalAccounts << "\n";
        for(int i=0;i<customers.size();i++) customers[i].printReport();
        cout << "Transactions:\n";
        for(int i=0;i<transactions.size();i++) transactions[i].print();
        cout << "---End Report---\n";
    }
};

int BankSystem::totalAccounts=0;

int main() {
    BankSystem bank;

    Customer c1(10,"Mahshid");
    Customer c2(22,"Yasaman");
    bank.addCustomer(c1);
    bank.addCustomer(c2);

    bank.createAccountForCustomer(10, 300.0, Account::CHECKING);
    bank.createAccountForCustomer(10, 1500.0, Account::SAVINGS);
    bank.createAccountForCustomer(22, 50.0, Account::CREDIT);

    Account* a1 = bank.findAccount(1);
    Account* a2 = bank.findAccount(2);
    Account* a3 = bank.findAccount(3);

    if(a1) a1->deposit(120.0);
    if(a2) a2->withdraw(500.0);
    if(a3 && a1) a3->transfer(*a1, 40.0);

    Transaction t1(101, Transaction::DEPOSIT, 120.0, "2025-06-05");
    Transaction t2(102, Transaction::WITHDRAWAL, 500.0, "2025-06-06");
    Transaction t3(103, Transaction::TRANSFER, 40.0, "2025-06-07");

    bank.recordTransaction(t1);
    bank.recordTransaction(t2);
    bank.recordTransaction(t3);

    Transaction sumTx = t1 + Transaction(110, Transaction::DEPOSIT, 15.0, "2025-06-08");
    cout << "tx sum: "; sumTx.print();

    bank.printReport();

    return 0;
}
