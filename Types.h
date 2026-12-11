// Types.h -Temporaty shared type which will be replaced with group version.
/*CSCE 306: OO Software Development
*  Group 4
*  Professor: Dr.Kim
*  Contributors: Ryoto Murachi
*  Start Date: 10/13/2026
*  CurDate: 11/28/2026
*/
#pragma once
#include <string>
#include <vector>

enum class Suit { Spades, Diamonds, Hearts, Clubs };

enum class CardRank {
    Two = 2, Three, Four, Five, Six, Seven, Eight, Nine, Ten,
    Jack, Queen, King, Ace // Ace can be both 1 and 14
};

class Card {
public:
    Card(Suit suit, CardRank rank) : suit_(suit), rank_(rank) {}
    Suit getSuit() const { return suit_; }
    CardRank getRank() const { return rank_; }
private:
    Suit suit_;
    CardRank rank_;
};

enum class Action { Fold, Call, Raise, Check, Quit };

struct StateGame {
    int pot = 0; // chips in the pot
    int amountToCall = 0; // chips needed to stay in the hand
    int minRaise = 0; // smallest raise on top of the call
    std::vector<Card> communityCards; // 0 (pre-flop), 3 (flop), 4 (turn), 5 (river)
    std::vector<int> opponentChips; // chips of each opponent still in the hand
    std::vector<std::string> opponentStatus;  
};