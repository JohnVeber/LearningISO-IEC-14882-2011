#include <iostream>
#include <cwchar>   // For wcslen() — the wide-character equivalent of strlen().
                    // Returns the number of wide characters (not bytes).
#include <clocale>  // For setlocale() — needed to configure the C locale.
                    // Without it, wcout/wcin cannot convert wide characters
                    // to the terminal encoding (UTF-8 on Debian).
using namespace std;

// Reverses the given wide-character string in place.
void reversit(wchar_t []); // Function prototype.

int main()
{
    // Use the system locale (reads LANG/LC_ALL). Without this call,
    // the locale stays "C", and wcout/wcin produce garbled output for Cyrillic.
    setlocale(LC_ALL, "");

    const int MAX = 80; // Maximum input length.
    wchar_t s[MAX];     // Input buffer.

    wcout << L"Enter a string:\n";
    // getline() reads a whole line (with spaces) and removes the newline.
    // get() would leave the newline in the buffer.
    wcin.getline(s, MAX);

    reversit(s); // Reverse the string in place.

    wcout << L"Result of reversal:\n" << s << endl;

    return 0;
}

// Reverses the given wide-character string in place.
void reversit(wchar_t str[])
{
    // Compute the length once: wcslen() walks the string, so calling it
    // on every iteration would be wasteful. wcslen() returns size_t.
    size_t len = wcslen(str);

    // Swap pairs from the ends towards the middle. Stopping at len/2
    // avoids undoing the work. For odd length, the middle stays in place.
    for (size_t i = 0; i < len / 2; i++)
    {
        wchar_t temp = str[i];          // Save the left character.
        str[i] = str[len - 1 - i];      // Copy the right to the left.
        str[len - 1 - i] = temp;        // Put the saved one on the right.
    }
}