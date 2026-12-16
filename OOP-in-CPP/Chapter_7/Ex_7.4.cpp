#include <iostream>
using namespace std;

int maxint(int*, int);

int main() {
    const int ARR_SIZE = 100; // 100 is a hardcode. Can be changed.
    int arr[ARR_SIZE];
    char answer = 'y';
    int i = 0;

    do {
        cout << "Enter number " << i + 1 << endl;
        cin >> arr[i];
        ++i;

        if (i <= (ARR_SIZE - 1)) {
            cout << "Do you want to enter another one (y/n)?: ";
            cin >> answer;
        }
        else {
            cout << "You have entered the maximum number of values." << endl;
            break;
        }
    } while (answer != 'n' && answer != 'N');

    int index = maxint(arr, i);
    cout << "The maximum of the entered numbers is: " << arr[index] << endl;
    cout << "It is element number " << index << " of the array." << endl;

    return 0;
}

int maxint(int* array, int amount) {
    int position = 0;
    for (int j = 1; j < amount; j++) {
        if (array[position] < array[j]) {
            position = j;
        }
    }
    return position;
}

// TODO:
// 1) Validate the y/n answer: accept only y/Y/n/N and reprompt otherwise.
// 2) Validate numeric input for array elements (handle non-numeric input).
// 3) Replace manual input validation with standard library facilities once covered (e.g. std::from_chars for numbers, std::expected for error handling).
// 4) Replace the hardcoded array size limit with a dynamic container (e.g. std::vector) or a dynamically allocated array once covered.