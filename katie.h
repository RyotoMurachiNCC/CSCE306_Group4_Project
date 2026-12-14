//Katie Butterworth
#pragma once
#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <random> //this is for cpp's shuffle method
#include <algorithm> //also for the shuffle method

// #include other files to be run as well

using namespace std;
//header file / declaration file. no implementation here!

enum class Suit { Clubs, Hearts, Diamonds, Spades };

enum class Rank { 
    Ace = 1, Two, Three, Four, Five, Six, Seven, Eight, Nine, Ten, Jack, Queen, King 
};

class Card {
private:
    Suit suit;
    Rank rank;

public:
    Card(Suit s, Rank r); 
    Suit getSuit() const;
    int getRank() const;
};

class Deck {
private:
    std::vector<Card> cards; 
    //int size();

public:
    Deck(); 
    int getSize() const;
    void Shuffle();
    Card DrawCard();
};
