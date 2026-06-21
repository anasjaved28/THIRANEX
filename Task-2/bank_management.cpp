#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <limits>
#include <ctime>
using namespace std;

// ─────────────────────────────────────────────
//  Transaction class
// ─────────────────────────────────────────────
class Transaction {
public:
    string type;   // DEPOSIT / WITHDRAW / TRANSFER
    double amount;
    double balanceAfter;
    string date;

    Transaction() {}
    Transaction(string t, double a, double b, string d)
        : type(t), amount(a), balanceAfter(b), date(d) {}
};

// ─────────────────────────────────────────────
//  BankAccount class
// ─────────────────────────────────────────────
class BankAccount {
private:
    int    accountNo;
    string holderName;
    string pin;          // stored as plain string (simple simulation)
    double balance;
    string accountType;  // SAVINGS / CURRENT
    vector<Transaction> history;

    string getCurrentDate() {
        time_t now = time(0);
        char buf[20];
        strftime(buf, sizeof(buf), "%d-%m-%Y %H:%M", localtime(&now));
        return string(buf);
    }

public:
    BankAccount() : accountNo(0), balance(0.0) {}

    BankAccount(int accNo, string name, string p, double initBal, string type)
        : accountNo(accNo), holderName(name), pin(p),
          balance(initBal), accountType(type) {}

    // ── Getters ──
    int    getAccountNo()   const { return accountNo; }
    string getHolderName()  const { return holderName; }
    double getBalance()     const { return balance; }
    string getAccountType() const { return accountType; }
    const vector<Transaction>& getHistory() const { return history; }

    bool verifyPin(const string& p) const { return pin == p; }

    // ── Operations ──
    bool deposit(double amount) {
        if (amount <= 0) return false;
        balance += amount;
        history.push_back(Transaction("DEPOSIT", amount, balance, getCurrentDate()));
        return true;
    }

    bool withdraw(double amount) {
        if (amount <= 0 || amount > balance) return false;
        balance -= amount;
        history.push_back(Transaction("WITHDRAW", amount, balance, getCurrentDate()));
        return true;
    }

    bool transfer(BankAccount& target, double amount) {
        if (amount <= 0 || amount > balance) return false;
        balance -= amount;
        history.push_back(Transaction(
            "TRANSFER OUT to Acc#" + to_string(target.accountNo),
            amount, balance, getCurrentDate()));
        target.balance += amount;
        target.history.push_back(Transaction(
            "TRANSFER IN from Acc#" + to_string(accountNo),
            amount, target.balance, getCurrentDate()));
        return true;
    }

    void changePin(const string& newPin) { pin = newPin; }

    // ── File serialisation ──
    void saveToFile(ofstream& fout) const {
        fout << accountNo << "\n"
             << holderName << "\n"
             << pin << "\n"
             << fixed << setprecision(2) << balance << "\n"
             << accountType << "\n";
        fout << history.size() << "\n";
        for (const auto& t : history)
            fout << t.type << "|" << t.amount << "|"
                 << t.balanceAfter << "|" << t.date << "\n";
        fout << "===\n";
    }

    bool loadFromFile(ifstream& fin) {
        string line;
        if (!getline(fin, line)) return false;
        try { accountNo = stoi(line); } catch (...) { return false; }
        if (!getline(fin, holderName))  return false;
        if (!getline(fin, pin))         return false;
        if (!getline(fin, line)) return false;
        try { balance = stod(line); }   catch (...) { return false; }
        if (!getline(fin, accountType)) return false;

        int hCount = 0;
        if (!getline(fin, line)) return false;
        try { hCount = stoi(line); }    catch (...) { return false; }

        history.clear();
        for (int i = 0; i < hCount; i++) {
            if (!getline(fin, line)) return false;
            // format: type|amount|balanceAfter|date
            Transaction t;
            size_t p1 = line.find('|');
            size_t p2 = line.find('|', p1+1);
            size_t p3 = line.find('|', p2+1);
            if (p1==string::npos||p2==string::npos||p3==string::npos) continue;
            t.type        = line.substr(0, p1);
            t.amount      = stod(line.substr(p1+1, p2-p1-1));
            t.balanceAfter= stod(line.substr(p2+1, p3-p2-1));
            t.date        = line.substr(p3+1);
            history.push_back(t);
        }
        getline(fin, line); // consume "==="
        return true;
    }
};

// ─────────────────────────────────────────────
//  Bank class  (manages all accounts)
// ─────────────────────────────────────────────
class Bank {
private:
    vector<BankAccount> accounts;
    const string DATA_FILE = "bank_data.txt";

    void saveAll() {
        ofstream fout(DATA_FILE, ios::trunc);
        for (auto& a : accounts) a.saveToFile(fout);
        fout.close();
    }

    void loadAll() {
        accounts.clear();
        ifstream fin(DATA_FILE);
        if (!fin) return;
        BankAccount acc;
        while (acc.loadFromFile(fin))
            accounts.push_back(acc);
        fin.close();
    }

    BankAccount* findAccount(int accNo) {
        for (auto& a : accounts)
            if (a.getAccountNo() == accNo) return &a;
        return nullptr;
    }

    int generateAccountNo() {
        if (accounts.empty()) return 100001;
        int maxNo = 0;
        for (const auto& a : accounts)
            maxNo = max(maxNo, a.getAccountNo());
        return maxNo + 1;
    }

public:
    Bank() { loadAll(); }

    // ── Create Account ──
    void createAccount() {
        printHeader("CREATE NEW ACCOUNT");

        string name, pin, type;
        double initDep;

        cout << "Account Holder Name : ";
        getline(cin, name);

        cout << "Account Type [1=Savings / 2=Current]: ";
        int t; cin >> t;
        type = (t == 2) ? "CURRENT" : "SAVINGS";

        cout << "Set 4-digit PIN     : ";
        cin  >> pin;
        if (pin.size() != 4) { cout << "PIN must be 4 digits.\n"; pauseScreen(); return; }

        cout << "Initial Deposit (min 500): Rs. ";
        cin  >> initDep;
        if (initDep < 500) { cout << "Minimum deposit is Rs. 500.\n"; pauseScreen(); return; }

        int accNo = generateAccountNo();
        BankAccount acc(accNo, name, pin, initDep, type);
        accounts.push_back(acc);
        saveAll();

        cout << "\n✔ Account created successfully!\n";
        cout << "  Your Account Number: " << accNo << "\n";
        cout << "  Keep it safe!\n";
        pauseScreen();
    }

    // ── Login & Account Menu ──
    void loginMenu() {
        printHeader("ACCOUNT LOGIN");

        int accNo;
        cout << "Enter Account Number: ";
        cin  >> accNo;

        BankAccount* acc = findAccount(accNo);
        if (!acc) {
            cout << "Account not found.\n";
            pauseScreen(); return;
        }

        string pin;
        cout << "Enter PIN           : ";
        cin  >> pin;
        if (!acc->verifyPin(pin)) {
            cout << "Incorrect PIN.\n";
            pauseScreen(); return;
        }

        // ── Logged-in sub-menu ──
        int choice;
        do {
            clearScreen();
            cout << "\n======================================\n";
            cout << "  Welcome, " << acc->getHolderName() << "\n";
            cout << "  Acc#: " << acc->getAccountNo()
                 << "  |  " << acc->getAccountType() << "\n";
            cout << "======================================\n";
            cout << "  [1] Check Balance\n";
            cout << "  [2] Deposit\n";
            cout << "  [3] Withdraw\n";
            cout << "  [4] Transfer Funds\n";
            cout << "  [5] Mini Statement\n";
            cout << "  [6] Change PIN\n";
            cout << "  [0] Logout\n";
            cout << "======================================\n";
            cout << "Choice: ";
            cin >> choice; cin.ignore(numeric_limits<streamsize>::max(), '\n');

            switch (choice) {
                case 1: checkBalance(*acc);         break;
                case 2: deposit(*acc);              break;
                case 3: withdraw(*acc);             break;
                case 4: transfer(*acc);             break;
                case 5: miniStatement(*acc);        break;
                case 6: changePin(*acc);            break;
                case 0: cout << "\nLogged out.\n"; pauseScreen(); break;
                default: cout << "Invalid choice.\n"; pauseScreen();
            }
        } while (choice != 0);

        saveAll(); // persist changes after session
    }

    void checkBalance(const BankAccount& acc) {
        printHeader("BALANCE ENQUIRY");
        cout << "Account No  : " << acc.getAccountNo()   << "\n";
        cout << "Holder Name : " << acc.getHolderName()  << "\n";
        cout << "Type        : " << acc.getAccountType() << "\n";
        cout << "Balance     : Rs. " << fixed << setprecision(2) << acc.getBalance() << "\n";
        pauseScreen();
    }

    void deposit(BankAccount& acc) {
        printHeader("DEPOSIT");
        double amount;
        cout << "Enter amount to deposit: Rs. ";
        cin  >> amount;
        if (acc.deposit(amount)) {
            saveAll();
            cout << "✔ Rs. " << fixed << setprecision(2) << amount << " deposited.\n";
            cout << "  New Balance: Rs. " << acc.getBalance() << "\n";
        } else {
            cout << "Invalid amount.\n";
        }
        pauseScreen();
    }

    void withdraw(BankAccount& acc) {
        printHeader("WITHDRAWAL");
        double amount;
        cout << "Current Balance: Rs. " << fixed << setprecision(2) << acc.getBalance() << "\n";
        cout << "Enter amount to withdraw: Rs. ";
        cin  >> amount;
        if (acc.withdraw(amount)) {
            saveAll();
            cout << "✔ Rs. " << fixed << setprecision(2) << amount << " withdrawn.\n";
            cout << "  Remaining Balance: Rs. " << acc.getBalance() << "\n";
        } else {
            cout << "Insufficient balance or invalid amount.\n";
        }
        pauseScreen();
    }

    void transfer(BankAccount& acc) {
        printHeader("FUND TRANSFER");
        int targetNo;
        double amount;
        cout << "Enter target Account Number: ";
        cin  >> targetNo;
        BankAccount* target = findAccount(targetNo);
        if (!target) { cout << "Target account not found.\n"; pauseScreen(); return; }
        if (target->getAccountNo() == acc.getAccountNo()) {
            cout << "Cannot transfer to the same account.\n"; pauseScreen(); return;
        }
        cout << "Transfer to: " << target->getHolderName() << "\n";
        cout << "Enter amount: Rs. ";
        cin  >> amount;
        if (acc.transfer(*target, amount)) {
            saveAll();
            cout << "✔ Rs. " << fixed << setprecision(2) << amount
                 << " transferred to " << target->getHolderName() << ".\n";
            cout << "  Your Balance: Rs. " << acc.getBalance() << "\n";
        } else {
            cout << "Insufficient balance or invalid amount.\n";
        }
        pauseScreen();
    }

    void miniStatement(const BankAccount& acc) {
        printHeader("MINI STATEMENT");
        const auto& h = acc.getHistory();
        if (h.empty()) { cout << "No transactions yet.\n"; pauseScreen(); return; }

        int start = max(0, (int)h.size() - 10); // last 10
        cout << left
             << setw(32) << "Type"
             << setw(12) << "Amount"
             << setw(14) << "Balance"
             << "Date\n";
        cout << string(72, '-') << "\n";
        for (int i = start; i < (int)h.size(); i++) {
            const auto& t = h[i];
            cout << left
                 << setw(32) << t.type
                 << "Rs." << setw(9) << fixed << setprecision(2) << t.amount
                 << "Rs." << setw(11) << t.balanceAfter
                 << t.date << "\n";
        }
        pauseScreen();
    }

    void changePin(BankAccount& acc) {
        printHeader("CHANGE PIN");
        string oldPin, newPin, confirm;
        cout << "Current PIN : ";  cin >> oldPin;
        if (!acc.verifyPin(oldPin)) { cout << "Incorrect PIN.\n"; pauseScreen(); return; }
        cout << "New PIN     : ";  cin >> newPin;
        if (newPin.size() != 4)  { cout << "PIN must be 4 digits.\n"; pauseScreen(); return; }
        cout << "Confirm PIN : ";  cin >> confirm;
        if (newPin != confirm)   { cout << "PINs do not match.\n"; pauseScreen(); return; }
        acc.changePin(newPin);
        saveAll();
        cout << "✔ PIN changed successfully.\n";
        pauseScreen();
    }

    // ── Admin: display all accounts ──
    void displayAllAccounts() {
        printHeader("ALL ACCOUNTS (Admin View)");
        if (accounts.empty()) { cout << "No accounts found.\n"; pauseScreen(); return; }
        cout << left
             << setw(10) << "Acc No"
             << setw(24) << "Holder Name"
             << setw(10) << "Type"
             << "Balance\n";
        cout << string(56, '-') << "\n";
        for (const auto& a : accounts)
            cout << left
                 << setw(10) << a.getAccountNo()
                 << setw(24) << a.getHolderName()
                 << setw(10) << a.getAccountType()
                 << "Rs. " << fixed << setprecision(2) << a.getBalance() << "\n";
        pauseScreen();
    }

    // ── Helpers ──
    static void clearScreen() {
#ifdef _WIN32
        system("cls");
#else
        system("clear");
#endif
    }

    static void pauseScreen() {
        cout << "\nPress Enter to continue...";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cin.get();
    }

    static void printHeader(const string& title) {
        cout << "\n======================================\n";
        cout << "   " << title << "\n";
        cout << "======================================\n";
    }
};

// ─────────────────────────────────────────────
//  Main
// ─────────────────────────────────────────────
int main() {
    Bank bank;
    int choice;

    do {
        Bank::clearScreen();
        cout << "\n======================================\n";
        cout << "     THIRANEX BANK — MAIN MENU\n";
        cout << "======================================\n";
        cout << "  [1] Create Account\n";
        cout << "  [2] Account Login\n";
        cout << "  [3] View All Accounts (Admin)\n";
        cout << "  [0] Exit\n";
        cout << "======================================\n";
        cout << "Choice: ";
        cin >> choice; cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1: bank.createAccount();       break;
            case 2: bank.loginMenu();           break;
            case 3: bank.displayAllAccounts();  break;
            case 0: cout << "\nThank you for banking with Thiranex!\n"; break;
            default: cout << "Invalid choice.\n"; Bank::pauseScreen();
        }
    } while (choice != 0);

    return 0;
}
