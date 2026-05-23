//main app

#include <iostream>
#include <string>
#include <vector>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <limits>
#include <algorithm>
using namespace std;

const string file_name = "Client.txt";
const string saparator = "#//#";

struct sClient {
    string account_number;
    string pincode;
    string full_name;
    string phone;
    double balance = 0.0;
};

struct sUser {
    string username;
    string password;
    short accessibility = 0;
};

sUser get_user() {
    sUser user;
    cout << "Enter username: ";
    cin >> user.username;
    cout << "Enter password: ";
    cin >> user.password;
    return user;
}
// Utility Functions
void clear_screen() {
    system("cls"); // Use "clear" for Linux/Mac
}

void wait_for_enter(const string& msg = "\nPress Enter to continue...") {
    cout << msg;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void print_menu() {
    cout <<
        "+------------------------------------------+\n"
        "|                MAIN MENU                 |\n"
        "+------------------------------------------+\n"
        "|  1) Show Clients list                    |\n"
        "|  2) Add New Client                       |\n"
        "|  3) Delete Client                        |\n"
        "|  4) Update Client Info                   |\n"
        "|  5) Find Client                          |\n"
        "|  6) Transactions                         |\n"
        "|  7) Manage Users                         |\n"
        "|  8) Logout                               |\n"
        "+------------------------------------------+\n";
}

vector<sUser> load_users_from_file(const string& users_file) {
    vector<sUser> users;
    ifstream file(users_file);
    if (!file) {
        cerr << "Error: could not open users file!" << endl;
        return users;
    }
    string line;
    while (getline(file, line)) {
        vector<string> result;
        size_t start = 0, pos;
        while ((pos = line.find(saparator, start)) != string::npos) {
            result.push_back(line.substr(start, pos - start));
            start = pos + saparator.length();
        }
        result.push_back(line.substr(start));
        if (result.size() >= 3) {
            sUser user;
            user.username = result[0];
            user.password = result[1];
            user.accessibility = stoi(result[2]);
            users.push_back(user);
        }
    }
    return users;
}
void print_transaction_menu() {
    cout <<
        "+------------------------------------------+\n"
        "|             TRANSACTION MENU             |\n"
        "+------------------------------------------+\n"
        "|  1) Deposit                              |\n"
        "|  2) Withdraw                             |\n"
        "|  3) Total Balances                       |\n"
        "|  4) Main Menu                            |\n"
        "+------------------------------------------+\n";
}

void print_manage_users_menu() {
    cout <<
        "+------------------------------------------+\n"
        "|              MANAGE USERS                |\n"
        "+------------------------------------------+\n"
        "|  1) List Users                           |\n"
        "|  2) Add New User                         |\n"
        "|  3) Delete User                          |\n"
        "|  4) Update User                          |\n"
        "|  5) Find User                            |\n"
        "|  6) Main Menu                            |\n"
        "+------------------------------------------+\n";
}

void print_clients_table(const vector<sClient>& vClients) {
    cout << "+-------------------+---------+----------------------+--------------------+---------------+\n";
    cout << "| Account Number    | Pincode | Full name            | Phone              | Balance       |\n";
    cout << "+-------------------+---------+----------------------+--------------------+---------------+\n";
    for (const auto& client : vClients) {
        cout << "| " << left << setw(18) << client.account_number
             << "| " << setw(8) << client.pincode
             << "| " << setw(21) << client.full_name
             << "| " << setw(19) << client.phone
             << "| " << setw(13) << fixed << setprecision(2) << client.balance
             << " |\n";
    }
    cout << "+-------------------+---------+----------------------+--------------------+---------------+\n";
}

void print_balances_table(const vector<sClient>& vClients) {
    cout << "+-------------------+-------------------------------+---------------+\n";
    cout << "| Account Number    | Full name                     | Balance       |\n";
    cout << "+-------------------+-------------------------------+---------------+\n";
    for (const auto& client : vClients) {
        cout << "| " << left << setw(18) << client.account_number
            << "| " << setw(30) << client.full_name
            << "| " << setw(13) << fixed << setprecision(2) << client.balance
            << "|\n";
    }
    cout << "+-------------------+-------------------------------+---------------+\n";
}

void splitString(const string& text, const string& separator, sClient& client) {
    vector<string> result;
    size_t start = 0, pos;
    while ((pos = text.find(separator, start)) != string::npos) {
        result.push_back(text.substr(start, pos - start));
        start = pos + separator.length();
    }
    result.push_back(text.substr(start));
    if (result.size() >= 5) {
        client.account_number = result[0];
        client.pincode = result[1];
        client.full_name = result[2];
        client.phone = result[3];
        client.balance = stod(result[4]);
    }
}

vector<sClient> load_clients_from_file() {
    vector<sClient> vClients;
    ifstream file(file_name);
    if (!file) {
        cerr << "Error: could not open file!" << endl;
        return vClients;
    }
    string line;
    while (getline(file, line)) {
        sClient client;
        splitString(line, saparator, client);
        vClients.push_back(client);
    }
    return vClients;
}

void save_clients_to_file(const vector<sClient>& vClients) {
    ofstream file(file_name, ios::out);
    if (!file) {
        cerr << "Error: could not open file " << file_name << endl;
        return;
    }
    for (const auto& client : vClients) {
        string line = client.account_number + saparator
            + client.pincode + saparator
            + client.full_name + saparator
            + client.phone + saparator
            + to_string(client.balance);
        file << line << "\n";
    }
    file.close();
}

int get_int_input(const string& prompt, int min, int max) {
    int answer;
    while (true) {
        cout << prompt;
        cin >> answer;
        if (!cin.fail() && answer >= min && answer <= max) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return answer;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Try again.\n";
    }
}

string get_account_number() {
    string account_number;
    cout << "Enter account number: ";
    getline(cin >> ws, account_number);
    return account_number;
}

int find_client_index(const vector<sClient>& vClients, const string& acc_number) {
    for (size_t i = 0; i < vClients.size(); ++i) {
        if (vClients[i].account_number == acc_number) return static_cast<int>(i);
    }
    return -1;
}

// Core Features
void show_client_list() {
    vector<sClient> vClients = load_clients_from_file();
    cout << "\nClient List (" << vClients.size() << " clients):\n";
    print_clients_table(vClients);
}

sClient new_client(const vector<sClient>& vClients) {
    sClient client;
    bool is_in_data;
    do {
        is_in_data = false;
        cout << "Enter the information below: \n";
        cout << "Account Number: ";
        getline(cin >> ws, client.account_number);
        if (find_client_index(vClients, client.account_number) != -1) {
            is_in_data = true;
            cout << "The account number " << client.account_number << " is already in use. Please try another.\n";
        }
    } while (is_in_data);
    cout << "Pincode: ";
    getline(cin, client.pincode);
    cout << "Full Name: ";
    getline(cin, client.full_name);
    cout << "Phone Number: ";
    getline(cin, client.phone);
    cout << "Balance: ";
    string balance_input;
    getline(cin, balance_input);
    client.balance = stod(balance_input);
    return client;
}

void add_new_client() {
    vector<sClient> vClients = load_clients_from_file();
    sClient client = new_client(vClients);
    vClients.push_back(client);
    save_clients_to_file(vClients);
    cout << "Client added successfully" << endl;
}

void delete_client() {
    vector<sClient> vClients = load_clients_from_file();
    string acc_number = get_account_number();
    int idx = find_client_index(vClients, acc_number);
    if (idx != -1) {
        vClients.erase(vClients.begin() + idx);
        save_clients_to_file(vClients);
        cout << "Client deleted successfully." << endl;
    } else {
        cout << "Account number not found!" << endl;
    }
}

void update_account_info() {
    vector<sClient> vClients = load_clients_from_file();
    string acc_number = get_account_number();
    int idx = find_client_index(vClients, acc_number);
    if (idx != -1) {
        cout << "Enter new pincode: ";
        getline(cin, vClients[idx].pincode);
        cout << "Enter new full name: ";
        getline(cin, vClients[idx].full_name);
        cout << "Enter new phone: ";
        getline(cin, vClients[idx].phone);
        cout << "Enter new balance: ";
        string balance_input;
        getline(cin, balance_input);
        vClients[idx].balance = stod(balance_input);
        save_clients_to_file(vClients);
        cout << "Client updated successfully." << endl;
    } else {
        cout << "Account number not found!" << endl;
    }
}

void find_client() {
    vector<sClient> vClients = load_clients_from_file();
    string acc_number = get_account_number();
    int idx = find_client_index(vClients, acc_number);
    if (idx != -1) {
        const sClient& client = vClients[idx];
        cout << "Client Information: " << endl;
        cout << "Account Number:\t" << client.account_number << endl;
        cout << "Pincode:\t" << client.pincode << endl;
        cout << "Full Name:\t" << client.full_name << endl;
        cout << "Phone Number:\t" << client.phone << endl;
        cout << "Balance:\t" << client.balance << endl;
    } else {
        cout << "Account number not found!" << endl;
    }
}

// Transaction Features
void deposit() {
    vector<sClient> vClients = load_clients_from_file();
    string acc_number = get_account_number();
    int idx = find_client_index(vClients, acc_number);
    if (idx != -1) {
        double amount;
        cout << "Enter amount you want to deposit: ";
        cin >> amount;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (amount > 0) {
            char answer;
            cout << "Are you sure about depositing " << amount << " to this account (Y-y :: N-n): ";
            cin >> answer;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (answer == 'Y' || answer == 'y') {
                vClients[idx].balance += amount;
                save_clients_to_file(vClients);
                cout << "Client new balance: " << vClients[idx].balance << endl;
                cout << "Transaction made successfully" << endl;
            }
        } else {
            cout << "You cannot deposit 0 or negative amount." << endl;
        }
    } else {
        cout << "Account number not found!" << endl;
    }
}

void withdraw() {
    vector<sClient> vClients = load_clients_from_file();
    string acc_number = get_account_number();
    int idx = find_client_index(vClients, acc_number);
    if (idx != -1) {
        double amount;
        cout << "Enter amount you want to withdraw: ";
        cin >> amount;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (amount > 0 && amount <= vClients[idx].balance) {
            char answer;
            cout << "Are you sure about withdrawing " << amount << " from this account (Y-y :: N-n): ";
            cin >> answer;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (answer == 'Y' || answer == 'y') {
                vClients[idx].balance -= amount;
                save_clients_to_file(vClients);
                cout << "Client new balance: " << vClients[idx].balance << endl;
                cout << "Transaction made successfully" << endl;
            }
        } else if (amount > vClients[idx].balance) {
            cout << "Balance is not enough!" << endl;
        } else {
            cout << "You cannot withdraw 0 or negative amount." << endl;
        }
    } else {
        cout << "Account number not found!" << endl;
    }
}

void total_balances() {
    vector<sClient> vClients = load_clients_from_file();
    double balances = 0;
    for (const auto& client : vClients) {
        balances += client.balance;
    }
    cout << "\nClient List (" << vClients.size() << " clients):\n";
    print_balances_table(vClients);
    cout << "\t\t\t\t Total Balances: " << balances << endl;
}

void transaction_menu() {
    while (true) {
        print_transaction_menu();
        int answer = get_int_input("Enter an option (1-4): ", 1, 4);
        clear_screen();
        switch (answer) {
        case 1: deposit(); break;
        case 2: withdraw(); break;
        case 3: total_balances(); break;
        case 4: return;
        }
        wait_for_enter();
        clear_screen();
    }
}

void log_in();
// Function to list all users
void list_users() {
    const string users_file = "Users.txt";
    vector<sUser> users = load_users_from_file(users_file);

    cout << "+-------------------+-------------------+-------------------+\n";
    cout << "| Username          | Password          | Accessibility     |\n";
    cout << "+-------------------+-------------------+-------------------+\n";
    for (const auto& user : users) {
        cout << "| " << left << setw(18) << user.username
             << "| " << setw(18) << user.password
             << "| " << setw(18) << user.accessibility
             << "|\n";
    }
    cout << "+-------------------+-------------------+-------------------+\n";
}

// Function to add a new user
void add_new_user() {
    const string users_file = "Users.txt";
    vector<sUser> users = load_users_from_file(users_file);

    sUser new_user;
    cout << "Enter username: ";
    getline(cin, new_user.username);

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter password: ";
    cin >> new_user.password;

    char full_access;
    cout << "Grant full access? (Y/N): ";
    cin >> full_access;
    new_user.accessibility = (full_access == 'Y' || full_access == 'y') ? -1 : 0;

    users.push_back(new_user);

    ofstream file(users_file, ios::out);
    for (const auto& user : users) {
        file << user.username << saparator
             << user.password << saparator
             << user.accessibility << "\n";
    }
    file.close();

    cout << "User added successfully.\n";
}

// Function to delete a user
void delete_user(const sUser& logged_in_user) {
    const string users_file = "Users.txt";
    vector<sUser> users = load_users_from_file(users_file);

    string username;
    cout << "Enter username to delete: ";
    cin >> username;

    // Check if the target username exists in the list
    auto it = find_if(users.begin(), users.end(), [&](const sUser& user) {
        return user.username == username;
    });

    if (it != users.end()) {
        // Prevent deletion of the "Admin" account
        if (it->username == "Admin") {
            cout << "Warning: The 'Admin' account cannot be deleted.\n";
            return; // Return to the previous screen
        }

        // Check if the logged-in user is deleting themselves
        if (logged_in_user.username == username) {
            char confirmation;
            cout << "Are you sure you want to delete your own account? (Y/N): ";
            cin >> confirmation;

            if (confirmation == 'Y' || confirmation == 'y') {
                users.erase(it); // Remove the user from the list
                ofstream file(users_file, ios::out);
                for (const auto& user : users) {
                    file << user.username << saparator
                         << user.password << saparator
                         << user.accessibility << "\n";
                }
                file.close();

                clear_screen();
                cout << "Your account has been deleted successfully.\n";
                wait_for_enter("Press any key to return to the login screen...");
                clear_screen();
                log_in(); // Redirect to the login screen
            } else {
                cout << "Account deletion canceled.\n";
            }
            return;
        }

        // Delete the target user
        users.erase(it);
        ofstream file(users_file, ios::out);
        for (const auto& user : users) {
            file << user.username << saparator
                 << user.password << saparator
                 << user.accessibility << "\n";
        }
        file.close();
        cout << "User deleted successfully.\n";
    } else {
        cout << "User not found.\n";
    }
}

// Function to update a user
void update_user() {
    const string users_file = "Users.txt";
    vector<sUser> users = load_users_from_file(users_file);

    string username;
    cout << "Enter username to update: ";
    cin >> username;

    auto it = find_if(users.begin(), users.end(), [&](const sUser& user) {
        return user.username == username;
    });

    if (it != users.end()) {
        // Update username
        string new_username;
        bool is_unique;
        do {
            is_unique = true;
            cout << "Enter new username: ";
            cin >> new_username;

            // Check if the new username is already in use
            for (const auto& user : users) {
                if (user.username == new_username && &user != &(*it)) {
                    is_unique = false;
                    cout << "The username \"" << new_username << "\" is already in use. Please try another.\n";
                    break;
                }
            }
        } while (!is_unique);

        it->username = new_username;

        // Update password
        cout << "Enter new password: ";
        cin >> it->password;

        char full_access;
        cout << "Grant full access? (Y/N): ";
        cin >> full_access;
        it->accessibility = (full_access == 'Y' || full_access == 'y') ? -1 : 0;

        ofstream file(users_file, ios::out);
        for (const auto& user : users) {
            file << user.username << saparator
                 << user.password << saparator
                 << user.accessibility << "\n";
        }
        file.close();

        cout << "User updated successfully.\n";
    } else {
        cout << "User not found.\n";
    }
}

// Function to find a user
void find_user() {
    const string users_file = "Users.txt";
    vector<sUser> users = load_users_from_file(users_file);

    string username;
    cout << "Enter username to find: ";
    cin >> username;

    auto it = find_if(users.begin(), users.end(), [&](const sUser& user) {
        return user.username == username;
    });

    if (it != users.end()) {
        cout << "User Information:\n";
        cout << "Username: " << it->username << "\n";
        cout << "Password: " << it->password << "\n";
        cout << "Accessibility: " << it->accessibility << "\n";
    } else {
        cout << "User not found.\n";
    }
}

// Manage Users Menu
void manage_users(const sUser& logged_in_user) {
    while (true) {
        print_manage_users_menu();
        int choice = get_int_input("Enter an option (1-6): ", 1, 6);
        clear_screen();

        if (logged_in_user.accessibility != -1) { // Check if the user does not have full access
            if (choice == 1) {
                list_users(); // Allow listing users
            } else if (choice == 6) {
                return; // Allow returning to the main menu
            } else {
                cout << "Access denied. You do not have permission to perform this action.\n";
            }
        } else { // Full access users
            switch (choice) {
            case 1: list_users(); break;
            case 2: add_new_user(); break;
            case 3: delete_user(logged_in_user); break; // Pass logged_in_user
            case 4: update_user(); break;
            case 5: find_user(); break;
            case 6: return; // Return to the main menu
            }
        }

        wait_for_enter();
        clear_screen();
    }
}



void program(const sUser& logged_in_user) {
    while (true) {
        clear_screen();
        cout <<
            "+------------------------------------------+\n"
            "|                MAIN MENU                 |\n"
            "+------------------------------------------+\n"
            "|  1) Show Clients list                    |\n"
            "|  2) Add New Client                       |\n"
            "|  3) Delete Client                        |\n"
            "|  4) Update Client Info                   |\n"
            "|  5) Find Client                          |\n"
            "|  6) Transactions                         |\n"
            "|  7) Manage Users                         |\n"
            "|  8) Logout                               |\n"
            "+------------------------------------------+\n";

        int answer = get_int_input("Enter an option (1-8): ", 1, 8);
        clear_screen();
        switch (answer) {
        case 1: show_client_list(); wait_for_enter(); break;
        case 2: add_new_client(); wait_for_enter(); break;
        case 3: delete_client(); wait_for_enter(); break;
        case 4: update_account_info(); wait_for_enter(); break;
        case 5: find_client(); wait_for_enter(); break;
        case 6: transaction_menu(); break;
        case 7: manage_users(logged_in_user); wait_for_enter(); break; // Pass logged_in_user
        case 8: 
            cout << "Logging out...\n"; 
            clear_screen();
            log_in(); // Return to the login screen
            return;
        }
    }
}

int main() {
    log_in(); // Start with the login process
    return 0;
}


void log_in() {
    const string users_file = "Users.txt"; // Path to the users file
    vector<sUser> users = load_users_from_file(users_file);
    sUser user = get_user();

    bool authenticated = false;
    for (const auto& u : users) {
        if (u.username == user.username && u.password == user.password) {
            authenticated = true;
            if (u.accessibility == -1 || u.accessibility == 0) {
                program(u); // Pass the logged-in user to the program function
            } else {
                cout << "Access denied. Your accessibility level is not sufficient." << endl;
            }
            break;
        }
    }

    if (!authenticated) {
        cout << "Invalid username or password. Please try again." << endl;
        log_in(); // Retry login
    }

}
