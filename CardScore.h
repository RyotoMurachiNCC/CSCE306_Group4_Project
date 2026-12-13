//Kacper Surowiak
#include <iostream>
#include <vector>
#include <memory>
#include "katie.h"

#ifndef CARDSCORE_H
#define CARDSCORE_H

class CardScore{
    private:
        static std::vector<std::unique_ptr<Card>> royalFlush; //sequence from 10 to Ace all with the sam suit
        static std::vector<std::unique_ptr<Card>> straightFlush; //sequence of 5 cards all with the same suit
        static std::vector<std::unique_ptr<Card>> fourofaKind; //4 of the same card rank
        static std::vector<std::unique_ptr<Card>> fullHouse; //three card and a pair
        static std::vector<std::unique_ptr<Card>> flush; //5 cards of the same suit
        static std::vector<std::unique_ptr<Card>> straight; //sequence of 5 cards
        static std::vector<std::unique_ptr<Card>> threeCard; //three of the same card rank
        static std::vector<std::unique_ptr<Card>> twoPair; //two different pairs of cards
        static std::vector<std::unique_ptr<Card>> onePair; //one pair of cards
        static std::vector<std::unique_ptr<Card>> highCard; //if all else fails, whoever has highest card wins.

    public:
        void getCardScore() const;
};


#endif