#include <iostream>
#include <string>
using namespace std;

class Employee {
private:
    string name;
    long number;
public:
    Employee() : name(""), number(0) {}

    void getdata() {
    // Repeat until a non-empty name is read.
    while (true) {
        cout << "Enter an employee name:\n";
        cin >> name;
        if (cin) break;
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid name. Try again.\n";
    }

    // Repeat until a valid long is read, with no trailing garbage.
    while (true) {
        cout << "Enter an employee number:\n";
        cin >> number;
        if (!cin) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid number. Try again.\n";
            continue;
        }

        // Read the rest of the line and check that it contains no
        // non-whitespace characters (i.e. nothing like "0x12" or "6h").
        string rest;
        getline(cin, rest);
        bool clean = true;
        for (char c : rest) {
            if (!isspace(static_cast<unsigned char>(c))) {
                clean = false;
                break;
            }
        }
        if (clean) {
            break;                 // valid number, line is clean
        }
        cout << "Invalid number. Try again.\n";
    }
}

    void putdata() const {
        cout << "Employee name is: " << name << endl;
        cout << "Employee number is: " << number << endl;
    }
};

int main() {
    const int SIZE = 3;
    Employee set[SIZE];
    char answer = 'y';
    int i = 0;

    do {
        set[i].getdata();
        i++;
        cout << "Do you want to enter one more employee (y/n)?\n";
        cin >> answer;

        // If the user wants to continue but array is already full - report it and stop.
        if ((answer != 'n' && answer != 'N') && (i == SIZE)) {
            cout << "Max size achieved. Employee data:\n";
            break;
        }
    } while (answer != 'n' && answer != 'N');

    // If the user stopped voluntarily (not because of overflow), print an additional header.
    if (answer == 'n' || answer == 'N') {
        cout << "Employee data:\n";
    }

    // 'i' holds the exact number of employees entered, so the output loop does not need any adjustments.
    for (int j = 0; j < i; j++) {
        set[j].putdata();
    }

    return 0;
}

// TODO:
// 1) Input validation need to be added.