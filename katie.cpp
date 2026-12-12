#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <random>
#include <algorithm> //random and algorithm for the shuffle method
#include "katie.h"

using namespace std;

//.cpp file means IMPLEMENTATION!!!!!


//don't forget unicode too!
//i will need a main function!!!
//check relationships with other classes as well. uml!

// --- card stuff ---

Card::Card(Suit s, Rank r) : suit(s), rank(r) {}

std::string Card::getSuit() const {
    switch (suit) {
        case Suit::Clubs:    return "Clubs";
        case Suit::Hearts:   return "Hearts";
        case Suit::Diamonds: return "Diamonds";
        case Suit::Spades:   return "Spades";
        default:             return "Unknown";
    }
}

int Card::getRank() const {
    return static_cast<int>(rank); // converts the enum to its int value (1-13)
}

// --- deck stuff---

Deck::Deck() {
    for (int s = 0; s < 4; ++s) { //for each suit and rank, enters a card into the deck to make a full one
        for (int r = 1; r <= 13; ++r) {
            cards.push_back(Card(static_cast<Suit>(s), static_cast<Rank>(r)));
        }
    }
}

int Deck::getSize() const {
    return cards.size();
}

void Deck::Shuffle() {
    std::random_device rd; //mersenne twister and random device for shuffling the deck
    std::mt19937 g(rd());
    std::shuffle(cards.begin(), cards.end(), g);
}
