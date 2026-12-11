// Display.cpp 
/*CSCE 306: OOP Software Development
*  Group 4
*  Professor: Dr.Kim
*  Contributors: Ryoto Murachi
*  Start Date: 12/04/2026
*  CurDate: 12/06/2026
*/
#include "Display.h"
#include <iostream>

namespace {
const std::string RED = "\033[31m";
const std::string RESET = "\033[0m";
const int TABLE_SIZE = 5;
}

// CHANGED: was Card::rankStr(). Reads getRank(); Ace works whether it is 14 or 1.
std::string Display::rankText(const Card& c) {
    const int rank = static_cast<int>(c.getRank());
    switch (rank) {
        case 11: return "J";
        case 12: return "Q";
        case 13: return "K";
        case 14: return "A";
        case 1:  return "A";
        default: return std::to_string(rank);
    }
}

// CHANGED: was Card::suitStr(). Reads getSuit() and uses the suit names, not their numbers.
std::string Display::suitText(const Card& c) {
    switch (c.getSuit()) {
        case Suit::Spades:   return "♠";
        case Suit::Hearts:   return "♥";
        case Suit::Diamonds: return "♦";
        case Suit::Clubs:    return "♣";
    }
    return "?";
}

// CHANGED: was Card::isRed()
bool Display::isRed(const Card& c) {
    return c.getSuit() == Suit::Hearts || c.getSuit() == Suit::Diamonds;
}

// ┌─────┐
// │A    │
// │  ♠  │
// │    A│
// └─────┘
Display::CardArt Display::faceUp(const Card& c) const {
    std::string r = rankText(c);   // CHANGED: was c.rankStr()
    std::string left = (r.size() == 1) ? r + " " : r; // "A " / "10"
    std::string right = (r.size() == 1) ? " " + r : r; // " A" / "10"
    std::string s = suitText(c);   // CHANGED: was c.suitStr()

    std::string on = (useColor && isRed(c)) ? RED : "";     // CHANGED: was c.isRed()
    std::string off = (useColor && isRed(c)) ? RESET : "";  // CHANGED: was c.isRed()

    return {
        "┌─────┐",
        "│" + on + left + off + "   │",
        "│  " + on + s + off + "  │",
        "│   " + on + right + off + "│",
        "└─────┘"
    };
}

Display::CardArt Display::faceDown() const {
    return {
        "┌─────┐",
        "│░░░░░│",
        "│░░░░░│",
        "│░░░░░│",
        "└─────┘"
    };
}

void Display::printRow(const std::vector<CardArt>& cards) const {
    for (int line = 0; line < 5; ++line) {
        for (size_t i = 0; i < cards.size(); ++i) {
            if (i) std::cout << ' ';
            std::cout << cards[i][line];
        }
        std::cout << '\n';
    }
}

void Display::showHand(const std::vector<Card>& hand) const {
    std::vector<CardArt> arts;
    for (const Card& c : hand) arts.push_back(faceUp(c));
    std::cout << "[ Your Hand ]\n";
    printRow(arts);
}

void Display::showTable(const std::vector<Card>& river, int revealed) const {
    std::vector<CardArt> arts;
    for (int i = 0; i < TABLE_SIZE; ++i) {
        if (i < revealed && i < static_cast<int>(river.size()))
            arts.push_back(faceUp(river[i]));
        else
            arts.push_back(faceDown());
    }
    std::cout << "[ Table ]\n";
    printRow(arts);
}

void Display::flipHand(const std::vector<Card>& hand) const {
    std::vector<CardArt> arts(hand.size(), faceDown());
    std::cout << "[ Hand ]\n";
    printRow(arts);
}

void Display::flipTable() const {
    std::vector<CardArt> arts(TABLE_SIZE, faceDown());
    std::cout << "[ Table ]\n";
    printRow(arts);
}
