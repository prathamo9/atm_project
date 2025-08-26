#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

class atm {
    string name[5] = {"Prashant", "Lalit", "Akash", "Shrey", "Naveen"};
    long int account_no[5] = {11111, 22222, 33333, 44444, 55555};
    int pin[5] = {12345, 23456, 34567, 45678, 56789};
    double salary[5] = {1000, 2000, 3000, 4000, 5000};
    vector<string> transactions[5];
    bool account_locked[5] = {false, false, false, false, false};

    void saveData() {
        ofstream outfile("atm_data.txt");
        for (int i = 0; i < 5; i++) {
            outfile << account_no[i] << " " << name[i] << " "
                    << pin[i] << " " << salary[i] << endl;
        }
        outfile.close();
    }

public:
    atm() {
        ifstream infile("atm_data.txt");
        if (infile.is_open()) {
            for (int i = 0; i < 5; i++) {
                infile >> account_no[i] >> name[i] >> pin[i] >> salary[i];
            }
            infile.close();
        }
    }

    void account_display() {
        cout << "\nWELCOME TO ATM MACHINE:" << endl;
        cout << "- Press button '1':" << endl;
    }

    int pinValidation(int index) {
        int entered_pin, attempts = 0;
        while (attempts < 3) {
            cout << "Enter 5-digit PIN: ";
            cin >> entered_pin;
            if (entered_pin == pin[index]) {
                return entered_pin;
            } else {
                attempts++;
                cout << " Invalid PIN! Attempts left: " << (3 - attempts) << "\n";
            }
        }
        cout << " Account locked due to multiple incorrect PIN attempts!\n";
        account_locked[index] = true;
        return -1;
    }

    void account_details() {
        int choice;
        cin >> choice;
        if (choice == 1) {
            while (true) {
                long int entered_account;
                cout << "Enter holder account number: ";
                cin >> entered_account;

                int index = -1;
                for (int i = 0; i < 5; i++) {
                    if (account_no[i] == entered_account) {
                        index = i;
                        break;
                    }
                }

                if (index == -1) {
                    cout << " Invalid Account Number! Please try again.\n";
                    continue;
                }

                if (account_locked[index]) {
                    cout << " This account is locked. Please contact customer service!\n";
                    continue;
                }

                int entered_pin = pinValidation(index);
                if (entered_pin == -1) continue;

                cout << "Holder Name: " << name[index] << endl;

                while (true) {
                    cout << "\n-> Check balance (Press 1)" << endl;
                    cout << "-> Withdraw money (Press 2)" << endl;
                    cout << "-> View Transaction History (Press 3)" << endl;
                    cout << "-> Change PIN (Press 4)" << endl;
                    cout << "-> Exit (Press 5)" << endl;
                    cout << "- Enter your choice: ";

                    int sub_choice;
                    cin >> sub_choice;

                    if (sub_choice == 1) {
                        cout << "Holder Total Balance: ₹" << salary[index] << endl;
                    } else if (sub_choice == 2) {
                        int withdraw_amount;
                        cout << "-> Enter amount to withdraw: ₹";
                        cin >> withdraw_amount;
                        if (withdraw_amount <= salary[index] && withdraw_amount > 0) {
                            salary[index] -= withdraw_amount;
                            cout << " Successfully Withdrawn ₹" << withdraw_amount << endl;
                            transactions[index].push_back("Withdraw: ₹" + to_string(withdraw_amount));
                            if (transactions[index].size() > 10)
                                transactions[index].erase(transactions[index].begin());
                            saveData();
                        } else {
                            cout << " Insufficient balance or invalid amount!\n";
                        }
                    } else if (sub_choice == 3) {
                        cout << "\n Transaction History: " << endl;
                        if (transactions[index].empty()) {
                            cout << "No Transactions Yet!\n";
                        } else {
                            for (const string &t : transactions[index]) {
                                cout << "- " << t << endl;
                            }
                        }
                    } else if (sub_choice == 4) {
                        int new_pin;
                        cout << "-> Enter new 5-digit PIN: ";
                        cin >> new_pin;
                        if (new_pin >= 10000 && new_pin <= 99999) {
                            pin[index] = new_pin;
                            cout << "PIN changed successfully!\n";
                            saveData();
                        } else {
                            cout << " Invalid PIN format!\n";
                        }
                    } else if (sub_choice == 5) {
                        cout << " Exit Successfully!\n";
                        break;
                    } else {
                        cout << " Invalid Choice! Please try again.\n";
                    }
                }
            }
        }
    }
};

int main() {
    atm a1;
    while (true) {
        a1.account_display();
        a1.account_details();
    }
    return 0;
}