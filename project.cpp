#include <iostream>
#include <fstream>
#include <cstring>
#include <ctime>
#include <iomanip>
#include <limits>
using namespace std;

// Transaction class using Linked List
class Transaction {
public:
    int transactionID;
    char type[50];
    double amount;
    char date[30];
    Transaction* next;
    
    Transaction(int id, const char* t, double amt) {
        transactionID = id;
        strcpy(type, t);
        amount = amt;
        next = NULL;
        time_t now = time(0);
        strcpy(date, ctime(&now));
    }
};

// Transaction Queue for maintaining history
class TransactionQueue {
private:
    Transaction* front;
    Transaction* rear;
    int count;
    int maxSize;
    
public:
    TransactionQueue(int size = 100) {
        front = rear = NULL;
        count = 0;
        maxSize = size;
    }
    
    void enqueue(int id, const char* type, double amount) {
        if (count >= maxSize) {
            Transaction* temp = front;
            front = front->next;
            delete temp;
            count--;
        }
        
        Transaction* newTrans = new Transaction(id, type, amount);
        if (rear == NULL) {
            front = rear = newTrans;
        } else {
            rear->next = newTrans;
            rear = newTrans;
        }
        count++;
    }
    
    void display() {
        if (front == NULL) {
            cout << "No transactions found.\n";
            return;
        }
        
        cout << "\n┌─────────────────────────────────────────────────────────────────────────┐\n";
        cout << "│                        TRANSACTION HISTORY                              │\n";
        cout << "├──────────┬────────────────────────────┬──────────────┬──────────────────┤\n";
        cout << "│   ID     │         TYPE               │    AMOUNT    │      DATE        │\n";
        cout << "├──────────┼────────────────────────────┼──────────────┼──────────────────┤\n";
        
        Transaction* temp = front;
        while (temp != NULL) {
            cout << "│ " << setw(8) << temp->transactionID << " │ ";
            cout << setw(26) << left << temp->type << " │ $";
            cout << setw(11) << right << fixed << setprecision(2) << temp->amount << " │ ";
            
            char shortDate[17];
            strncpy(shortDate, temp->date, 16);
            shortDate[16] = '\0';
            cout << setw(16) << left << shortDate << " │\n";
            
            temp = temp->next;
        }
        cout << "└──────────┴────────────────────────────┴──────────────┴──────────────────┘\n";
    }
    
    ~TransactionQueue() {
        Transaction* temp = front;
        while (temp != NULL) {
            Transaction* del = temp;
            temp = temp->next;
            delete del;
        }
    }
};

// Base Account class
class Account {
protected:
    int accountNumber;
    char name[50];
    char accountType[20];
    double balance;
    char pin[7];
    TransactionQueue* transactions;
    static int accountCounter;
    static int transactionCounter;
    
public:
    Account* next;
    
    Account() {
        accountNumber = 0;
        strcpy(name, "");
        strcpy(accountType, "");
        balance = 0.0;
        strcpy(pin, "");
        next = NULL;
        transactions = new TransactionQueue();
    }
    
    virtual void createAccount() {
        accountNumber = ++accountCounter;
        cout << "\n╔═══════════════════════════════════════════════════════╗\n";
        cout << "║           CREATE NEW ACCOUNT                          ║\n";
        cout << "╚═══════════════════════════════════════════════════════╝\n";
        cout << "Account Number (Auto-generated): " << accountNumber << endl;
        
        cout << "Enter Full Name: ";
        cin.ignore();
        cin.getline(name, 50);
        
        while (strlen(name) < 3) {
            cout << "Error: Name must be at least 3 characters. Enter again: ";
            cin.getline(name, 50);
        }
        
        cout << "Enter Initial Deposit (Minimum $100): $";
        while (!(cin >> balance) || balance < 100) {
            cout << "Error: Invalid amount. Minimum $100 required: $";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        
        cout << "Set 6-digit PIN: ";
        cin >> pin;
        while (strlen(pin) != 6) {
            cout << "Error: PIN must be exactly 6 digits. Try again: ";
            cin >> pin;
        }
        
        transactions->enqueue(++transactionCounter, "Account Created", balance);
        cout << "\n✓ Account created successfully!\n";
        cout << "═══════════════════════════════════════════════════════\n";
    }
    
    void addTransaction(const char* type, double amount) {
        transactions->enqueue(++transactionCounter, type, amount);
    }
    
    virtual void displayAccount() {
        cout << "\n╔═══════════════════════════════════════════════════════╗\n";
        cout << "║              ACCOUNT DETAILS                          ║\n";
        cout << "╠═══════════════════════════════════════════════════════╣\n";
        cout << "║ Account Number : " << setw(34) << left << accountNumber << "║\n";
        cout << "║ Account Holder : " << setw(34) << left << name << "║\n";
        cout << "║ Account Type   : " << setw(34) << left << accountType << "║\n";
        cout << "║ Balance        : $" << setw(33) << left << fixed << setprecision(2) << balance << "║\n";
        cout << "╚═══════════════════════════════════════════════════════╝\n";
    }
    
    void displayTransactions() {
        transactions->display();
    }
    
    bool verifyPIN() {
        char inputPIN[7];
        int attempts = 0;
        while (attempts < 3) {
            cout << "Enter PIN: ";
            cin >> inputPIN;
            if (strcmp(pin, inputPIN) == 0) {
                return true;
            }
            attempts++;
            if (attempts < 3) {
                cout << "❌ Invalid PIN! " << (3 - attempts) << " attempt(s) remaining.\n";
            }
        }
        cout << "❌ Maximum attempts exceeded. Access denied.\n";
        return false;
    }
    
    void deposit(double amount) {
        if (amount <= 0) {
            cout << "❌ Error: Amount must be positive!\n";
            return;
        }
        if (amount > 1000000) {
            cout << "❌ Error: Maximum deposit limit is $1,000,000\n";
            return;
        }
        balance += amount;
        addTransaction("Deposit", amount);
        cout << "✓ Deposit successful!\n";
        cout << "New Balance: $" << fixed << setprecision(2) << balance << endl;
    }
    
    virtual bool withdraw(double amount) {
        if (amount <= 0) {
            cout << "❌ Error: Amount must be positive!\n";
            return false;
        }
        if (amount > balance) {
            cout << "❌ Error: Insufficient balance!\n";
            cout << "Available Balance: $" << balance << endl;
            return false;
        }
        balance -= amount;
        addTransaction("Withdrawal", amount);
        cout << "✓ Withdrawal successful!\n";
        cout << "New Balance: $" << fixed << setprecision(2) << balance << endl;
        return true;
    }
    
    void updateDetails() {
        cout << "\n╔═══════════════════════════════════════════════════════╗\n";
        cout << "║           UPDATE ACCOUNT DETAILS                      ║\n";
        cout << "╚═══════════════════════════════════════════════════════╝\n";
        
        char newName[50];
        cout << "Current Name: " << name << endl;
        cout << "Enter New Name (or press Enter to keep current): ";
        cin.ignore();
        cin.getline(newName, 50);
        
        if (strlen(newName) > 0) {
            strcpy(name, newName);
            cout << "✓ Name updated successfully!\n";
        }
        
        char newPIN[7];
        cout << "Do you want to change PIN? (y/n): ";
        char choice;
        cin >> choice;
        if (choice == 'y' || choice == 'Y') {
            cout << "Enter Old PIN: ";
            char oldPIN[7];
            cin >> oldPIN;
            if (strcmp(pin, oldPIN) == 0) {
                cout << "Enter New 6-digit PIN: ";
                cin >> newPIN;
                while (strlen(newPIN) != 6) {
                    cout << "Error: PIN must be 6 digits. Try again: ";
                    cin >> newPIN;
                }
                strcpy(pin, newPIN);
                cout << "✓ PIN updated successfully!\n";
            } else {
                cout << "❌ Invalid old PIN. PIN not changed.\n";
            }
        }
    }
    
    int getAccountNumber() { return accountNumber; }
    double getBalance() { return balance; }
    void setBalance(double b) { balance = b; }
    char* getName() { return name; }
    char* getAccountType() { return accountType; }
    
    virtual void saveToFile(ofstream& file) {
        file.write((char*)&accountNumber, sizeof(accountNumber));
        file.write(name, sizeof(name));
        file.write(accountType, sizeof(accountType));
        file.write((char*)&balance, sizeof(balance));
        file.write(pin, sizeof(pin));
    }
    
    virtual void loadFromFile(ifstream& file) {
        file.read((char*)&accountNumber, sizeof(accountNumber));
        file.read(name, sizeof(name));
        file.read(accountType, sizeof(accountType));
        file.read((char*)&balance, sizeof(balance));
        file.read(pin, sizeof(pin));
        if (accountNumber > accountCounter) {
            accountCounter = accountNumber;
        }
    }
    
    virtual ~Account() {
        delete transactions;
    }
};

int Account::accountCounter = 1000;
int Account::transactionCounter = 5000;

// Savings Account with Interest
class SavingsAccount : public Account {
private:
    double interestRate;
    double minimumBalance;
    
public:
    SavingsAccount() : Account() {
        strcpy(accountType, "Savings");
        interestRate = 3.5;
        minimumBalance = 100.0;
    }
    
    void createAccount() override {
        Account::createAccount();
        cout << "Interest Rate  : " << interestRate << "% per annum\n";
        cout << "Minimum Balance: $" << minimumBalance << endl;
    }
    
    void calculateInterest() {
        if (balance < minimumBalance) {
            cout << "⚠ Warning: Balance below minimum. Interest not applicable.\n";
            return;
        }
        double interest = (balance * interestRate) / 100;
        balance += interest;
        addTransaction("Interest Credited", interest);
        cout << "✓ Interest of $" << fixed << setprecision(2) << interest << " credited.\n";
        cout << "New Balance: $" << balance << endl;
    }
    
    bool withdraw(double amount) override {
        if (amount <= 0) {
            cout << "❌ Error: Amount must be positive!\n";
            return false;
        }
        if (balance - amount < minimumBalance) {
            cout << "❌ Error: Withdrawal would violate minimum balance requirement!\n";
            cout << "Minimum Balance Required: $" << minimumBalance << endl;
            cout << "Current Balance: $" << balance << endl;
            cout << "Maximum Withdrawable: $" << (balance - minimumBalance) << endl;
            return false;
        }
        balance -= amount;
        addTransaction("Withdrawal", amount);
        cout << "✓ Withdrawal successful!\n";
        cout << "New Balance: $" << fixed << setprecision(2) << balance << endl;
        return true;
    }
    
    void displayAccount() override {
        cout << "\n╔═══════════════════════════════════════════════════════╗\n";
        cout << "║           SAVINGS ACCOUNT DETAILS                     ║\n";
        cout << "╠═══════════════════════════════════════════════════════╣\n";
        cout << "║ Account Number  : " << setw(33) << left << accountNumber << "║\n";
        cout << "║ Account Holder  : " << setw(33) << left << name << "║\n";
        cout << "║ Account Type    : " << setw(33) << left << accountType << "║\n";
        cout << "║ Balance         : $" << setw(32) << left << fixed << setprecision(2) << balance << "║\n";
        cout << "║ Interest Rate   : " << setw(32) << left << (to_string(interestRate) + "%") << "║\n";
        cout << "║ Minimum Balance : $" << setw(32) << left << minimumBalance << "║\n";
        cout << "╚═══════════════════════════════════════════════════════╝\n";
    }
};

// Current Account with Overdraft
class CurrentAccount : public Account {
private:
    double minimumBalance;
    double overdraftLimit;
    
public:
    CurrentAccount() : Account() {
        strcpy(accountType, "Current");
        minimumBalance = 1000.0;
        overdraftLimit = 5000.0;
    }
    
    void createAccount() override {
        Account::createAccount();
        cout << "Minimum Balance : $" << minimumBalance << endl;
        cout << "Overdraft Limit : $" << overdraftLimit << endl;
    }
    
    bool withdraw(double amount) override {
        if (amount <= 0) {
            cout << "❌ Error: Amount must be positive!\n";
            return false;
        }
        if (balance - amount < -overdraftLimit) {
            cout << "❌ Error: Overdraft limit exceeded!\n";
            cout << "Current Balance: $" << balance << endl;
            cout << "Overdraft Limit: $" << overdraftLimit << endl;
            cout << "Maximum Withdrawable: $" << (balance + overdraftLimit) << endl;
            return false;
        }
        balance -= amount;
        addTransaction("Withdrawal", amount);
        
        if (balance < 0) {
            cout << "⚠ Warning: Account in overdraft mode!\n";
        } else if (balance < minimumBalance) {
            cout << "⚠ Warning: Balance below minimum balance!\n";
        }
        
        cout << "✓ Withdrawal successful!\n";
        cout << "New Balance: $" << fixed << setprecision(2) << balance << endl;
        return true;
    }
    
    void displayAccount() override {
        cout << "\n╔═══════════════════════════════════════════════════════╗\n";
        cout << "║           CURRENT ACCOUNT DETAILS                     ║\n";
        cout << "╠═══════════════════════════════════════════════════════╣\n";
        cout << "║ Account Number  : " << setw(33) << left << accountNumber << "║\n";
        cout << "║ Account Holder  : " << setw(33) << left << name << "║\n";
        cout << "║ Account Type    : " << setw(33) << left << accountType << "║\n";
        cout << "║ Balance         : $" << setw(32) << left << fixed << setprecision(2) << balance << "║\n";
        cout << "║ Minimum Balance : $" << setw(32) << left << minimumBalance << "║\n";
        cout << "║ Overdraft Limit : $" << setw(32) << left << overdraftLimit << "║\n";
        cout << "╚═══════════════════════════════════════════════════════╝\n";
    }
};

// Bank Management System with Hash Table for Fast Search
class BankSystem {
private:
    Account* head;
    
    // Hash Table for O(1) search optimization
    static const int HASH_SIZE = 100;
    Account* hashTable[HASH_SIZE];
    
    int hashFunction(int accNum) {
        return accNum % HASH_SIZE;
    }
    
    void addToHashTable(Account* acc) {
        int index = hashFunction(acc->getAccountNumber());
        acc->next = hashTable[index];
        hashTable[index] = acc;
    }
    
    void clearInput() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    
public:
    BankSystem() {
        head = NULL;
        for (int i = 0; i < HASH_SIZE; i++) {
            hashTable[i] = NULL;
        }
        loadAccounts();
    }
    
    int getAccountTypeChoice() {
        int choice;
        cout << "\n┌─────────────────────────────────────┐\n";
        cout << "│      SELECT ACCOUNT TYPE            │\n";
        cout << "├─────────────────────────────────────┤\n";
        cout << "│  1. Savings Account                 │\n";
        cout << "│  2. Current Account                 │\n";
        cout << "└─────────────────────────────────────┘\n";
        cout << "Enter choice: ";
        
        while (!(cin >> choice) || (choice != 1 && choice != 2)) {
            cout << "❌ Invalid input! Please enter 1 or 2: ";
            clearInput();
        }
        return choice;
    }
    
    void addAccount() {
        Account* newAccount = NULL;
        int choice = getAccountTypeChoice();
        
        if (choice == 1) {
            newAccount = new SavingsAccount();
        } else {
            newAccount = new CurrentAccount();
        }
        
        newAccount->createAccount();
        
        // Add to linked list
        if (head == NULL) {
            head = newAccount;
        } else {
            Account* temp = head;
            while (temp->next != NULL) {
                temp = temp->next;
            }
            temp->next = newAccount;
        }
        
        saveAccounts();
    }
    
    Account* searchAccount(int accNum) {
        Account* temp = head;
        while (temp != NULL) {
            if (temp->getAccountNumber() == accNum) {
                return temp;
            }
            temp = temp->next;
        }
        return NULL;
    }
    
    Account* searchAccountByType(int accNum, const char* type) {
        Account* acc = searchAccount(accNum);
        if (acc != NULL && strcmp(acc->getAccountType(), type) == 0) {
            return acc;
        }
        return NULL;
    }
    
    void displayAccount() {
        int choice = getAccountTypeChoice();
        
        int accNum;
        cout << "\nEnter Account Number: ";
        while (!(cin >> accNum) || accNum <= 1000) {
            cout << "❌ Invalid account number! Try again: ";
            clearInput();
        }
        
        const char* type = (choice == 1) ? "Savings" : "Current";
        Account* acc = searchAccountByType(accNum, type);
        
        if (acc == NULL) {
            cout << "❌ " << type << " Account not found!\n";
            return;
        }
        
        if (!acc->verifyPIN()) {
            return;
        }
        
        acc->displayAccount();
    }
    
    void displayAllAccounts() {
        int choice = getAccountTypeChoice();
        
        if (head == NULL) {
            cout << "\n❌ No accounts found!\n";
            return;
        }
        
        const char* type = (choice == 1) ? "Savings" : "Current";
        bool found = false;
        
        cout << "\n═══════════════════════════════════════════════════════\n";
        cout << "         ALL " << type << " ACCOUNTS\n";
        cout << "═══════════════════════════════════════════════════════\n";
        
        Account* temp = head;
        while (temp != NULL) {
            if (strcmp(temp->getAccountType(), type) == 0) {
                temp->displayAccount();
                found = true;
            }
            temp = temp->next;
        }
        
        if (!found) {
            cout << "❌ No " << type << " accounts found!\n";
        }
    }
    
    void depositMoney() {
        int choice = getAccountTypeChoice();
        
        int accNum;
        cout << "\nEnter Account Number: ";
        while (!(cin >> accNum) || accNum <= 1000) {
            cout << "❌ Invalid account number! Try again: ";
            clearInput();
        }
        
        const char* type = (choice == 1) ? "Savings" : "Current";
        Account* acc = searchAccountByType(accNum, type);
        
        if (acc == NULL) {
            cout << "❌ " << type << " Account not found!\n";
            return;
        }
        
        double amount;
        cout << "Enter amount to deposit: $";
        while (!(cin >> amount) || amount <= 0) {
            cout << "❌ Invalid amount! Enter positive value: $";
            clearInput();
        }
        
        acc->deposit(amount);
        saveAccounts();
    }
    
    void withdrawMoney() {
        int choice = getAccountTypeChoice();
        
        int accNum;
        cout << "\nEnter Account Number: ";
        while (!(cin >> accNum) || accNum <= 1000) {
            cout << "❌ Invalid account number! Try again: ";
            clearInput();
        }
        
        const char* type = (choice == 1) ? "Savings" : "Current";
        Account* acc = searchAccountByType(accNum, type);
        
        if (acc == NULL) {
            cout << "❌ " << type << " Account not found!\n";
            return;
        }
        
        if (!acc->verifyPIN()) {
            return;
        }
        
        double amount;
        cout << "Enter amount to withdraw: $";
        while (!(cin >> amount) || amount <= 0) {
            cout << "❌ Invalid amount! Enter positive value: $";
            clearInput();
        }
        
        if (acc->withdraw(amount)) {
            saveAccounts();
        }
    }
    
    void transferMoney() {
        cout << "\n┌─────────────────────────────────────┐\n";
        cout << "│      SELECT TRANSFER TYPE           │\n";
        cout << "├─────────────────────────────────────┤\n";
        cout << "│  1. Savings  → Savings              │\n";
        cout << "│  2. Current  → Current              │\n";
        cout << "│  3. Savings  → Current              │\n";
        cout << "│  4. Current  → Savings              │\n";
        cout << "└─────────────────────────────────────┘\n";
        cout << "Enter choice: ";
        
        int choice;
        while (!(cin >> choice) || choice < 1 || choice > 4) {
            cout << "❌ Invalid choice! Enter 1-4: ";
            clearInput();
        }
        
        const char* sourceType;
        const char* destType;
        
        switch (choice) {
            case 1:
                sourceType = "Savings";
                destType = "Savings";
                break;
            case 2:
                sourceType = "Current";
                destType = "Current";
                break;
            case 3:
                sourceType = "Savings";
                destType = "Current";
                break;
            case 4:
                sourceType = "Current";
                destType = "Savings";
                break;
        }
        
        int fromAcc;
        cout << "\nEnter Source " << sourceType << " Account Number: ";
        while (!(cin >> fromAcc) || fromAcc <= 1000) {
            cout << "❌ Invalid account number! Try again: ";
            clearInput();
        }
        
        Account* source = searchAccountByType(fromAcc, sourceType);
        if (source == NULL) {
            cout << "❌ Source " << sourceType << " account not found!\n";
            return;
        }
        
        if (!source->verifyPIN()) {
            return;
        }
        
        int toAcc;
        cout << "Enter Destination " << destType << " Account Number: ";
        while (!(cin >> toAcc) || toAcc <= 1000) {
            cout << "❌ Invalid account number! Try again: ";
            clearInput();
        }
        
        if (fromAcc == toAcc && strcmp(sourceType, destType) == 0) {
            cout << "❌ Error: Cannot transfer to the same account!\n";
            return;
        }
        
        Account* dest = searchAccountByType(toAcc, destType);
        if (dest == NULL) {
            cout << "❌ Destination " << destType << " account not found!\n";
            return;
        }
        
        double amount;
        cout << "Enter amount to transfer: $";
        while (!(cin >> amount) || amount <= 0) {
            cout << "❌ Invalid amount! Enter positive value: $";
            clearInput();
        }
        
        cout << "\n--- Transfer Summary ---\n";
        cout << "From: " << source->getName() << " (A/C: " << fromAcc << ") - " << sourceType << "\n";
        cout << "To  : " << dest->getName() << " (A/C: " << toAcc << ") - " << destType << "\n";
        cout << "Amount: $" << fixed << setprecision(2) << amount << endl;
        cout << "\nConfirm transfer? (y/n): ";
        
        char confirm;
        cin >> confirm;
        if (confirm != 'y' && confirm != 'Y') {
            cout << "❌ Transfer cancelled.\n";
            return;
        }
        
        if (source->withdraw(amount)) {
            dest->deposit(amount);
            
            char transferMsg[100];
            sprintf(transferMsg, "Transfer to A/C %d", toAcc);
            source->addTransaction(transferMsg, amount);
            
            sprintf(transferMsg, "Transfer from A/C %d", fromAcc);
            dest->addTransaction(transferMsg, amount);
            
            cout << "\n✓ Transfer completed successfully!\n";
            saveAccounts();
        }
    }
    
    void updateAccount() {
        int choice = getAccountTypeChoice();
        
        int accNum;
        cout << "\nEnter Account Number: ";
        while (!(cin >> accNum) || accNum <= 1000) {
            cout << "❌ Invalid account number! Try again: ";
            clearInput();
        }
        
        const char* type = (choice == 1) ? "Savings" : "Current";
        Account* acc = searchAccountByType(accNum, type);
        
        if (acc == NULL) {
            cout << "❌ " << type << " Account not found!\n";
            return;
        }
        
        if (!acc->verifyPIN()) {
            return;
        }
        
        acc->updateDetails();
        saveAccounts();
    }
    
    void deleteAccount() {
        int choice = getAccountTypeChoice();
        
        int accNum;
        cout << "\nEnter Account Number to delete: ";
        while (!(cin >> accNum) || accNum <= 1000) {
            cout << "❌ Invalid account number! Try again: ";
            clearInput();
        }
        
        if (head == NULL) {
            cout << "❌ No accounts exist!\n";
            return;
        }
        
        const char* type = (choice == 1) ? "Savings" : "Current";
        Account* temp = head;
        Account* prev = NULL;
        
        // Search for account with matching number and type
        while (temp != NULL) {
            if (temp->getAccountNumber() == accNum && strcmp(temp->getAccountType(), type) == 0) {
                break;
            }
            prev = temp;
            temp = temp->next;
        }
        
        if (temp == NULL) {
            cout << "❌ " << type << " Account not found!\n";
            return;
        }
        
        if (!temp->verifyPIN()) {
            return;
        }
        
        cout << "\n⚠ WARNING: This action cannot be undone!\n";
        cout << "Account Balance: $" << fixed << setprecision(2) << temp->getBalance() << endl;
        cout << "Are you sure you want to delete this account? (y/n): ";
        
        char confirm;
        cin >> confirm;
        if (confirm != 'y' && confirm != 'Y') {
            cout << "❌ Deletion cancelled.\n";
            return;
        }
        
        if (prev == NULL) {
            head = temp->next;
        } else {
            prev->next = temp->next;
        }
        
        delete temp;
        cout << "✓ Account deleted successfully!\n";
        saveAccounts();
    }
    
    void viewTransactions() {
        int choice = getAccountTypeChoice();
        
        int accNum;
        cout << "\nEnter Account Number: ";
        while (!(cin >> accNum) || accNum <= 1000) {
            cout << "❌ Invalid account number! Try again: ";
            clearInput();
        }
        
        const char* type = (choice == 1) ? "Savings" : "Current";
        Account* acc = searchAccountByType(accNum, type);
        
        if (acc == NULL) {
            cout << "❌ " << type << " Account not found!\n";
            return;
        }
        
        if (!acc->verifyPIN()) {
            return;
        }
        
        acc->displayTransactions();
    }
    
    void calculateInterest() {
        int accNum;
        cout << "\nEnter Savings Account Number: ";
        while (!(cin >> accNum) || accNum <= 1000) {
            cout << "❌ Invalid account number! Try again: ";
            clearInput();
        }
        
        Account* acc = searchAccountByType(accNum, "Savings");
        if (acc == NULL) {
            cout << "❌ Savings Account not found!\n";
            return;
        }
        
        if (!acc->verifyPIN()) {
            return;
        }
        
        SavingsAccount* savAcc = dynamic_cast<SavingsAccount*>(acc);
        if (savAcc != NULL) {
            savAcc->calculateInterest();
            saveAccounts();
        }
    }
    
    void saveAccounts() {
        ofstream file("accounts.dat", ios::binary | ios::trunc);
        if (!file) {
            cout << "❌ Error: Unable to save accounts!\n";
            return;
        }
        
        int count = 0;
        Account* temp = head;
        while (temp != NULL) {
            count++;
            temp = temp->next;
        }
        file.write((char*)&count, sizeof(count));
        
        temp = head;
        while (temp != NULL) {
            temp->saveToFile(file);
            temp = temp->next;
        }
        
        file.close();
    }
    
    void loadAccounts() {
        ifstream file("accounts.dat", ios::binary);
        if (!file) {
            return;
        }
        
        int count = 0;
        file.read((char*)&count, sizeof(count));
        
        for (int i = 0; i < count && !file.eof(); i++) {
            Account* newAccount = new Account();
            newAccount->loadFromFile(file);
            
            if (file.fail()) {
                delete newAccount;
                break;
            }
            
            if (head == NULL) {
                head = newAccount;
            } else {
                Account* temp = head;
                while (temp->next != NULL) {
                    temp = temp->next;
                }
                temp->next = newAccount;
            }
        }
        
        file.close();
    }
    
    void displayStatistics() {
        if (head == NULL) {
            cout << "\n❌ No accounts in system!\n";
            return;
        }
        
        int totalAccounts = 0;
        int savingsCount = 0;
        int currentCount = 0;
        double totalBalance = 0.0;
        double savingsBalance = 0.0;
        double currentBalance = 0.0;
        
        Account* temp = head;
        while (temp != NULL) {
            totalAccounts++;
            totalBalance += temp->getBalance();
            
            if (strcmp(temp->getAccountType(), "Savings") == 0) {
                savingsCount++;
                savingsBalance += temp->getBalance();
            } else {
                currentCount++;
                currentBalance += temp->getBalance();
            }
            temp = temp->next;
        }
        
        cout << "\n╔═══════════════════════════════════════════════════════╗\n";
        cout << "║              BANK STATISTICS                          ║\n";
        cout << "╠═══════════════════════════════════════════════════════╣\n";
        cout << "║ Total Accounts       : " << setw(30) << left << totalAccounts << "║\n";
        cout << "║ Savings Accounts     : " << setw(30) << left << savingsCount << "║\n";
        cout << "║ Current Accounts     : " << setw(30) << left << currentCount << "║\n";
        cout << "║ Total Bank Balance   : $" << setw(29) << left << fixed << setprecision(2) << totalBalance << "║\n";
        cout << "║ Savings Balance      : $" << setw(29) << left << savingsBalance << "║\n";
        cout << "║ Current Balance      : $" << setw(29) << left << currentBalance << "║\n";
        cout << "╚═══════════════════════════════════════════════════════╝\n";
    }
    
    ~BankSystem() {
        Account* temp = head;
        while (temp != NULL) {
            Account* del = temp;
            temp = temp->next;
            delete del;
        }
    }
};

void displayMainMenu() {
    cout << "\n╔════════════════════════════════════════════════════════╗\n";
    cout << "║                                                        ║\n";
    cout << "║        🏦  BANK MANAGEMENT SYSTEM  🏦                  ║\n";
    cout << "║                                                        ║\n";
    cout << "╠════════════════════════════════════════════════════════╣\n";
    cout << "║                                                        ║\n";
    cout << "║  1.  Create New Account                                ║\n";
    cout << "║  2.  Display Account Details                           ║\n";
    cout << "║  3.  Display All Accounts                              ║\n";
    cout << "║  4.  Deposit Money                                     ║\n";
    cout << "║  5.  Withdraw Money                                    ║\n";
    cout << "║  6.  Transfer Money                                    ║\n";
    cout << "║  7.  Update Account Details                            ║\n";
    cout << "║  8.  Delete Account                                    ║\n";
    cout << "║  9.  View Transaction History                          ║\n";
    cout << "║  10. Calculate Interest (Savings Only)                 ║\n";
    cout << "║  11. Bank Statistics                                   ║\n";
    cout << "║  12. Exit                                              ║\n";
    cout << "║                                                        ║\n";
    cout << "╚════════════════════════════════════════════════════════╝\n";
    cout << "Enter your choice: ";
}

int main() {
    BankSystem bank;
    int choice;
    
    cout << "\n╔════════════════════════════════════════════════════════╗\n";
    cout << "║                                                        ║\n";
    cout << "║            WELCOME TO BANK MANAGEMENT SYSTEM           ║\n";
    cout << "║                                                        ║\n";
    cout << "║              Developed By: Group Members               ║\n";
    cout << "║          Abdul Basit, Asad Ali, M Zain                 ║\n";
    cout << "║                                                        ║\n";
    cout << "╚════════════════════════════════════════════════════════╝\n";
    
    do {
        displayMainMenu();
        
        while (!(cin >> choice)) {
            cout << "❌ Invalid input! Please enter a number: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        
        switch (choice) {
            case 1:
                bank.addAccount();
                break;
            case 2:
                bank.displayAccount();
                break;
            case 3:
                bank.displayAllAccounts();
                break;
            case 4:
                bank.depositMoney();
                break;
            case 5:
                bank.withdrawMoney();
                break;
            case 6:
                bank.transferMoney();
                break;
            case 7:
                bank.updateAccount();
                break;
            case 8:
                bank.deleteAccount();
                break;
            case 9:
                bank.viewTransactions();
                break;
            case 10:
                bank.calculateInterest();
                break;
            case 11:
                bank.displayStatistics();
                break;
            case 12:
                cout << "\n╔════════════════════════════════════════════════════════╗\n";
                cout << "║                                                        ║\n";
                cout << "║      Thank you for using Bank Management System!      ║\n";
                cout << "║                   Have a great day!                    ║\n";
                cout << "║                                                        ║\n";
                cout << "╚════════════════════════════════════════════════════════╝\n\n";
                break;
            default:
                cout << "\n❌ Invalid choice! Please select 1-12.\n";
        }
        
        if (choice != 12) {
            cout << "\nPress Enter to continue...";
            cin.ignore();
            cin.get();
        }
        
    } while (choice != 12);
    
    return 0;
}