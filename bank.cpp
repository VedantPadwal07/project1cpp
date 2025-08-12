#include <iostream>
#include <vector>
#include <fstream>
#include <string>

using namespace std;

class BankAcc{
private:
    int pin;
    int accno;

public:
    string name;
    double initialBal;

    void setPin(int p){
        pin = p;
    }

    int getPin() const{
        return pin;
    }

    void setAccNo(int num){
        accno = num;
    }

    int getAccNo(){
        return accno;
    }

};


int mainmenu1();
void createacc();
void saveacc();
void loadAcctsToVec();
void login();
void loggedin(BankAcc *user);


vector<BankAcc> acc;
int lastAccNo = 10000;

int mainmenu1(){

    cout << "= = = = = = = welcome in our bank = = = = = = =" << endl << endl ;
    int choice;
    while (true){

        cout << "1. Create Account" << endl;
        cout << "2. Login" << endl;
        cout << "3. Exit" << endl;

        cout << "Enter the choice: ";
        cin >> choice;

        if (choice == 1){
            createacc();
        }
        else if (choice == 2){
            login();
        }
        else if (choice == 3){
            cout << "Goodbye!" << endl;
            return 0;
        }
        else{
            cout << "Invalid choice, try again" << endl;
        }
    }
    return 0;
}

void createacc(){
    BankAcc newAcc;

    newAcc.setAccNo(++lastAccNo); // give acc no

    cout << "Enter Your Name: ";
    cin.ignore();
    getline(cin, newAcc.name);

    // entering PIN
    int tempPin;
    while (true){
        cout << "Enter 4-digit PIN: ";
        cin >> tempPin;
        if (tempPin >= 1000 && tempPin <= 9999){
            newAcc.setPin(tempPin);
            break;
        }
        cout << "\n!! INVALID PIN, re-enter it !!\n\n";
    }

    // entering initial balance
    cout << "Enter the Initial Balance: ";
    cin >> newAcc.initialBal;

    // store in vector
    acc.push_back(newAcc);
    cout << endl;
    cout << "-----Account created successfully-----" << endl
         << endl;

    saveacc();
    return;
}

void login(){

    int accnum, accpin;
    cout << "Enter your ACC NO: ";
    cin >> accnum;
    cout << "Enter your PIN: ";
    cin >> accpin;

    bool found = false;
    BankAcc *user = nullptr;
    for (auto &a : acc){
        if (a.getAccNo() == accnum){
            found = true;
            if (a.getPin() == accpin){
                user = &a;
                break;
            }
            else{
                cout << "Incorrect PIN. Returning to main menu." << endl
                     << endl;
                return;
            }
        }
    }

    if (!found){
        cout << "Account number not found. Returning to main menu." << endl
             << endl;
        return;
    }

    else{
        loggedin(user);
    }
}

void loggedin(BankAcc *user){

    cout << "= = = = = = = = You Are Successfully LOGGED IN = = = = = = = =" << endl;
    cout << "1. check bank balance" << endl;
    cout << "2. Deposit Money" << endl;
    cout << "3. withdraw Money" << endl;
    cout << "4. LOG OUT " << endl;
    int choice;
    cout << "Enter the choice: ";
    cin >> choice;

    if (choice == 1){
        cout << "Your Balance is: " << user->initialBal << endl
             << endl;
        loggedin(user);
    }
    else if (choice == 2){
        int deposit;
        cout << "Enter amount to Deposit: ";
        cin >> deposit;
        user->initialBal += deposit;
        saveacc();
        cout << endl;
        cout << "Deposit of " << deposit << " completed successfully. !!" << endl
             << endl;

        loggedin(user);
    }
    else if (choice == 3){
        int withdraw;
        cout << "Enter amount to Withdraw:  ";
        cin >> withdraw;
        if (withdraw > user->initialBal){
            cout << "!! Insufficient balance !! " << endl
                 << endl;

            loggedin(user);
        }
        else{
            user->initialBal -= withdraw;
            saveacc();
            cout << "Withdrawal of " << withdraw << " completed successfully. !! " << endl
                 << endl;

            loggedin(user);
        }
    }
    else if (choice == 4){
        cout << "Logged out successfully !!" << endl << endl;
        return;
    }
}

void saveacc(){

    ofstream file("accounts.txt");

    for (auto &a : acc){
        file << a.getAccNo() << "|" << a.name << "|" << a.getPin() << "|" << a.initialBal << endl;
    }

    file.close();
}

void loadAcctsToVec(){
    ifstream file("accounts.txt");

    string line;

    while (getline(file, line)){ 
        // run upto end of strings in file

        int pos1 = line.find("|");
        int pos2 = line.find("|", pos1 + 1);
        int pos3 = line.find("|", pos2 + 1);

        if (pos1 == -1 || pos2 == -1 || pos3 == -1){ 
            // if wrong string (i.e., | not present)
            continue;
        }

        // getting those name pin & balance
        int accno = stoi(line.substr(0, pos1));
        string name = line.substr(pos1 + 1, pos2 - pos1 - 1);
        int pin = stoi(line.substr(pos2 + 1, pos3 - pos2 - 1));
        double balance = stod(line.substr(pos3 + 1));

        // object created to put in vector
        BankAcc temp;
        temp.setAccNo(accno);
        temp.name = name;
        temp.setPin(pin);
        temp.initialBal = balance;

        acc.push_back(temp);
        if (accno > lastAccNo){
            lastAccNo = accno;
        }
    }

    file.close();
}

int main(){
    loadAcctsToVec();
    mainmenu1();
    return 0;
}