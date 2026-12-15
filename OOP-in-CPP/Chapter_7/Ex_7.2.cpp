#include <iostream>
#include <string>
using namespace std;

constexpr int IGNORE_LIMIT = 1000; // Max characters to discard in cin.ignore().

class Employee {
private:
    string name; // Name cannot contain internal spaces.
    long number;
public:
    Employee() : name(""), number(0) {} // Default constructor: initializes name with an empty string and number with 0.

    void getdata() {
    while (true) { // Repeat until a non-empty name is read.
        cout << "Enter an employee name:\n";
        cin >> name; // Read up to the first whitespace character.
        if (cin) break;
        cin.clear(); // Reset error flags (failbit, eofbit, badbit).
        cin.ignore(IGNORE_LIMIT, '\n'); // Remove up to IGNORE_LIMIT characters or until '\n' (inclusive) so the
        // next read does not see the leftover newline as input.
        cout << "Invalid name. Try again.\n";
    }

    while (true) { // Repeat until a valid long is read, with no trailing garbage.
        cout << "Enter an employee number:\n";
        cin >> number; // Leading zeros are lost here: `long` stores a numeric value, not the original text.
        if (!cin) {
            cin.clear();
            cin.ignore(IGNORE_LIMIT, '\n');
            cout << "Invalid number. Try again.\n";
            continue;
        }

        // After `cin >> number`, any trailing characters on the same line (e.g. the "x12" in "0x12") remain in the buffer.
        // `getline` reads the rest of that line into `rest` so we can inspect it.
        string rest;
        getline(cin, rest);
        bool clean = true; // Assume the input is clean until we find a non-whitespace character.
        for (char c : rest) { // Range-based for (C++11, beyond Chapter 7; see Chapter 15 for STL).
            // Check every character in the remainder of the line.
            if (!isspace(static_cast<unsigned char>(c))) {
                // static_cast<unsigned char> is required because isspace() expects an unsigned char value (or EOF);
                // Passing a negative char value is UB in this case.
                clean = false;
                break;
            }
        }
        if (clean) {
            break; // Valid number, line is clean.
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
    const int SIZE = 100;
    Employee set[SIZE];
    char answer = 'y';
    int i = 0;

    do {
        set[i].getdata();
        i++;
        // Repeat until a valid y/Y/n/N is entered.
        while (true) {
            cout << "Do you want to enter one more employee (y/n)?\n";
            cin >> answer; // If this is changed to getline(),
            // the leftover '\n' from previous input will be read as an empty answer —
            // the validation loop must be updated accordingly.
            if (answer == 'y' || answer == 'Y' || answer == 'n' || answer == 'N') {
                break;
            }
            cout << "Invalid input. Please enter y or n.\n";
            cin.ignore(IGNORE_LIMIT, '\n'); // Discard the rest of the invalid line.
        }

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
// 1) Replace manual input validation with standard library facilities when they are covered later:
//              std::from_chars (C++17) for safe string-to-number conversion, and
//              std::expected (C++23) for error handling without exceptions.
// 2) Replace the hardcoded IGNORE_LIMIT in cin.ignore with the maximum stream size (e.g. from <limits>)
// to guarantee the whole line is discarded regardless of its length.