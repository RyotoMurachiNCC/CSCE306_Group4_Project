// Display.h
/*CSCE 306: OOP Software Development
*  Group 4
*  Professor: Dr.Kim
*  Contributors: Ryoto Murachi
*  Start Date: 12/04/2026
*  CurDate: 12/06/2026
*/
#pragma once
#include <string>
#include <vector>
#include "Types.h"   // CHANGED: was "Card.h" - uses the same Card / Suit as Player (UML Card)

class Display {
public:
    explicit Display(bool useColor = true) : useColor(useColor) {}

    // Show the player's hand (2 cards) face up
    void showHand(const std::vector<Card>& hand) const;

    // Show the 5 community cards. revealed = number of face-up cards
    // 0: pre-flop / 3: flop / 4: turn / 5: river
    void showTable(const std::vector<Card>& river, int revealed) const;

    // Show a hand face down (e.g. a bot player's hand)
    void flipHand(const std::vector<Card>& hand) const;

    // Show all 5 community cards face down
    void flipTable() const;

private:
    bool useColor; // Draw hearts/diamonds in red (ANSI color)

    using CardArt = std::vector<std::string>; // one card = 5 lines of text

    CardArt faceUp(const Card& c) const;
    CardArt faceDown() const;
    void printRow(const std::vector<CardArt>& cards) const;

    // CHANGED: these used to be Card::rankStr(), suitStr() and isRed().
    // The UML Card only has getSuit() and getRank(), so Display builds the text itself.
    static std::string rankText(const Card& c);
    static std::string suitText(const Card& c);
    static bool isRed(const Card& c);
};
