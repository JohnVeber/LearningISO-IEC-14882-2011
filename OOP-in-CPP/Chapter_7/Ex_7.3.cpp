#include <iostream>
using namespace std;

constexpr float INCHES_PER_FOOT = 12.0f;
class Distance {
private:
    int feet;
    float inches;
public:
    Distance() : feet(0), inches(0.0f) {} // The `f` suffix makes the literal float; for 0.0 it is not strictly needed, but it keeps the type explicit.
    void getdist() {
        cout << "Enter feet: ";
        cin >> feet;
        cout << "Enter inches: ";
        cin >> inches;
    }

    void showdist() const {
        cout << feet << "'-" << inches << '"'; // No escaping is needed: only the delimiter matching the literal's own delimiter must be escaped.
    }

    void add_dist(Distance d1, Distance d2) { // Adds two Distance objects (from ENGLCON, Chapter 6). Passed by value (inefficient, but kept as in the book).
        inches = d1.inches + d2.inches;
        feet = d1.feet + d2.feet + static_cast<int>(inches / INCHES_PER_FOOT); // We use explicit cast to suppresses -Wconversion warnings about implicit float-to-int narrowing.
        inches = inches - static_cast<int>(inches / INCHES_PER_FOOT) * INCHES_PER_FOOT; // Subtract the whole INCHES_PER_FOOT-inch chunks (already moved into feet) and keep the remainder in inches.
    }
    // div_dist() is taken from the book (page 307), and is used to compute the average after the sum of all intervals has been accumulated.
    void div_dist(Distance d2, int divisor) { // Divides a Distance by an integer divisor. Passed by value (inefficient, but kept as in the book).
        // Convert d2 to feet: whole feet plus inches converted to a fraction of a foot.
        float floatFeet = d2.feet + d2.inches / INCHES_PER_FOOT; // Inches may exceed INCHES_PER_FOOT; dividing by INCHES_PER_FOOT folds the whole
        // 12-inch chunks into feet, while the remainder stays in the fractional part.

        // Get the average in feet.
        float temp = floatFeet /= divisor; // The fractional part (including the leftover inches) is preserved in temp and later converted back to inches.
        feet = int(floatFeet); // Extract whole feet from the average (legacy functional-cast syntax).
        // The fractional part is not lost: it remains in temp and is converted to inches on the next line.
        inches = (temp - feet) * INCHES_PER_FOOT; // Convert the fractional part back to inches.
    }
};

int main() {
    const int MAX_AMOUNT = 100;
    Distance dist[MAX_AMOUNT];
    int n = 0;
    char answer = 'y';

    do {
        if (n >= MAX_AMOUNT) {
            cout << "Maximum number of distances reached.\n";
            break;
        }
        cout << "Enter distance number " << n + 1 << ":\n";
        dist[n++].getdist();
        cout << "Continue (y/n)? ";
        cin >> answer;
    } while (answer != 'n' && answer != 'N');

    Distance sum; // Zero-initialized by the default constructor.
    for (int j = 0; j < n; j++) {
        Distance temp;
        temp.add_dist(sum, dist[j]);
        sum = temp;
    }

    Distance average;
    average.div_dist(sum, n);

    cout << "\nAverage distance is: ";
    average.showdist();
    cout << endl;

    return 0;
}

// TODO:
// 1) Validate all user input (feet, inches, and the y/n answer).
// 2) For char input, check that only y/Y/n/N are accepted.
// 3) Replace manual validation with standard library facilities once covered (e.g. std::from_chars for numbers, std::expected for error handling).
// 4) Replace the hardcoded input limits with numeric_limits<streamsize>::max() where appropriate.
// 5) Guard div_dist against divisor == 0 (UB case).