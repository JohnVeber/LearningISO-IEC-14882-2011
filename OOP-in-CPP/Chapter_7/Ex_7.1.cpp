#include <iostream>
#include <cwchar>  // For wcslen() - the wide-character equivalent of strlen().
#include <clocale> // For setlocale() - without it wcout/wcin cannot correctly convert wide characters to terminal encoding (UTF-8 for Debian).
using namespace std;

void reversit(wchar_t []); // Function prototype: reverses the string in place.

int main(){
    // Lafore's book targets MSVC/Windows, where Cyrillic in the console often uses code page 1251.
    // I compile with g++ on Linux, where the terminal expects UTF-8.
    // Calling setlocale(LC_ALL, "") tells the library: "take the locale from the system environment" (LANG/LC_ALL).
    // Without this, wcout/wcin cannot convert wide characters to UTF-8 bytes, and Cyrillic will be printed as garbled text.
    setlocale(LC_ALL, "");

    const int MAX = 80; // Maximum input length.
    wchar_t s[MAX];     // Buffer for the wide-character string.
    // wchar_t is a built-in C++ type for wide characters. Unlike char, its size isn't fixed by the standard - it's implementation-defined.
    // On Windows (MSVC compiler) it's 2 bytes (UTF-16), while on Linux (g++) it's 4 bytes (UTF-32).
    // That's why I use wchar_t and its associated functions here: on Linux, one wchar_t holds exactly one Unicode code point,
    // so reversing a string character by character works correctly for Cyrillic and other non-ASCII text.

    // In the book, cin.get(str, MAX) is used for input with spaces.
    // We use wcin.getline() instead because:
    // 1) we work with wchar_t (wide characters), not char;
    // 2) getline() removes the '\n' from the stream, while get() leaves it, which can interfere with subsequent input.
    wcout << L"Enter a string:\n";
    wcin.getline(s, MAX);

    reversit(s); // Reverse the string in place.

    wcout << L"Result of reversal:\n" << s << endl;

    return 0;
}

void reversit(wchar_t str[]){ // Reverses the string in place.
    // The book uses strlen() from <cstring>.
    // We work with wchar_t, so we use wcslen() from <cwchar>: it returns the number of wide characters (not bytes) before the terminating L'\0'.
    // The result is stored in size_t - the standard unsigned type for sizes and indices, which is exactly what wcslen() returns.
    size_t len = wcslen(str);

    // Swap characters from the ends towards the middle.
    // Stopping at len/2 is important: otherwise we would reverse the string twice and return it to its original state.
    // For an odd length, the middle character stays in place.
    for (size_t i = 0; i < len / 2; i++){
        wchar_t temp = str[i];     // Save the left character.
        str[i] = str[len - 1 - i]; // Copy the right one to the left.
        str[len - 1 - i] = temp;   // Put the saved left one on the right.
    }
}

// TODO:
// 1. Зачем wcout в выводе обычных фраз ? Из-за локали?