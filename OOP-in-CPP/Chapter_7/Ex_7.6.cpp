#include <iostream>
#include <cstdlib>

#include <ctime>
using namespace std;
enum Suit { clubs, diamonds, hearts, spades }; // clubs = 0, diamonds = 1 etc.
// Numbers from 2 to 10 are ordinary values.
const int jack = 11;
const int queen = 12;
const int king = 13;
const int ace = 14;

class card{
private:
    int number;
    Suit suit;
public:
    card(){ } // Constructor.
    void set( int n, Suit s ){ // Set the card's value.
        suit = s;
        number = n;
    }
    void display()const; // Show the card.
};

void card::display()const{
    if(number >= 2 && number <= 10)
        cout << number;
    else{
        switch(number){
            case jack:  cout << 'J'; break;
            case queen: cout << 'Q'; break;
            case king:  cout << 'K'; break;
            case ace:   cout << 'A'; break;
        }
    }
    // Lafore's original code used control codes (3, 4, 5, 6) that rendered as card suits only in the old CP437 code page (MS-DOS/Windows).
    // On Linux with UTF-8 those codes are non-printable control characters, so we use the standard Unicode suit symbols instead.
    switch(suit){
        case clubs:    cout << "\u2663"; break; // ♣
        case diamonds: cout << "\u2666"; break; // ♦
        case hearts:   cout << "\u2665"; break; // ♥
        case spades:   cout << "\u2660"; break; // ♠
    }
}

int main(){
    card deck[52];
    int j;
    cout << endl;
    for(j = 0; j < 52; j++){ // Create the ordered deck of cards.
        int num = (j % 13) + 2;
        Suit su = Suit (j / 13); // First 13 cards will have clubs suit etc.
        deck[j].set(num, su);
    }
    // Show the original deck.
    cout << "Original deck:\n";
    for(j = 0;j < 52;j++){
        deck[j].display();
        cout << "  ";
        if(!((j + 1) %13)) // Start a new line after every 13th card.
        cout << endl;
    }
    srand(static_cast<unsigned int>(time(NULL))); // Initialize the random number generator;
    // time() returns time_t, while srand() expects unsigned int, so the cast is explicit.
    for(j = 0;j < 52;j++){
        int k = rand() % 52; // Pick a random card.
        card temp = deck[j]; // Swap it with the current card.
        deck[j] = deck[k];
        deck[k] = temp;
    }
    // Deal using a two-dimensional array.
    const int players = 4;
    const int cardsOnHand = 13;
    card hands[players][cardsOnHand]; // Array of arrays of card objects.

    // Deal the shuffled deck into four hands.
    for (int i = 0; i < players; i++) {
        for (int j = 0; j < cardsOnHand; j++) {
            hands[i][j] = deck[(i*cardsOnHand)+j];
        }
    }
    // Print the hands:
    cout << "\nThe deal resulted in:";
    for(int i = 0;i < players;i++){
        cout << "\nHand of player #" << (i + 1) << ":\n";
        for(int j = 0; j < cardsOnHand; j++){
            hands[i][j].display();
            cout << " ";
        }
        cout << endl;
    }
    return 0;
}

// TODO:
// 1) Use std::shuffle (from <algorithm> and <random>) instead of rand() % 52 for an uniform shuffle.
// 2) Initialize card fields in the default constructor to avoid uninitialized data.
// 3) Consider replacing using namespace std; with explicit std:: qualifications.
// 4) Add static_assert(players * cardsOnHand == 52) to catch mismatched constants.