//Kacper Surowiak
#pragma once
#include <string>
#include <vector>
#include "katie.h"

class Player;

// Scores the best 5-card poker hand out of a player's 2 cards + the river (up to 7 cards).
// The score is a list of numbers: {category, tiebreak ranks...}.
// Two scores are compared number by number, so the higher category wins first,
// then the higher ranks. Equal scores mean a split pot.
class CardScore {
public:
    // Categories, from weakest to strongest
    enum Category {
        HighCard = 0, OnePair, TwoPair, ThreeOfAKind, Straight,
        Flush, FullHouse, FourOfAKind, StraightFlush, RoyalFlush
    };

    CardScore(const std::vector<Card>& hand, const std::vector<Card>& river);

    const std::vector<int>& getCardScore() const; // e.g. a pair of Kings with A, 9, 4 -> {1, 13, 14, 9, 4}
    int getCategory() const; // 0 High Card ... 9 Royal Flush
    std::string getName() const; // "One Pair", "Flush", ...

    bool operator>(const CardScore& other) const;
    bool operator<(const CardScore& other) const;
    bool operator==(const CardScore& other) const;

    // Used by Table at the showdown: returns the player(s) with the best hand.
    // More than one player means a split pot.
    static std::vector<Player*> findWinners(const std::vector<Player*>& players,
                                            const std::vector<Card>& river);

private:
    std::vector<int> score_;

    static int rankValue(const Card& card); // 2..14, Ace = 14
    static int suitIndex(const Card& card); // 0..3
    static int straightHigh(const bool present[15]); // high card of the best straight, 0 if none
};
