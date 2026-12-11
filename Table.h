//Kacper Surowiak
#include <iostream>
#include <string>
#include <vector>
#include "CardScore.h"
#include "Player.h"

#include <limits>
#include <algorithm>
//#include "StartMenu.h"
//#include "Pot.h"
//#include "Display.h"
#include "Deck.h"

#ifndef TABLE_H
#define TABLE_H

class Table {
    private:

        //int totalGames_; //to determine who goes first after first game is finished
        int firstPlayer_;
        //int pot; //pot stuff stored in an object, use .getPot() to access it
        std::vector<std::unique_ptr<Card>> river; //switch int with Cards class once you get it
        std::vector<std::unique_ptr<Player>> order; //keeps track of player order
        int currentPlayer_; //increment which keeps track of the current Player
        int currentAnte_;

        std::vector<std::unique_ptr<Player>> tie;

    public:
        void assignPosition(Player);
        void removePosition(); //due to the nature of vector.erase() we will get rid of the current player if they fold
        
        //int getCurr(int currentPlayer);
        void setCurr(int currentPlayer);
        
        void takeTurn(std::unique_ptr<Player> Player); //added
        //^^player class^^
        //vv Card and Pot classes vv
        std::unique_ptr<Card> drawCard(); //used in deal function to get a card from the deck
        void dealCardToPlayer(std::unique_ptr<Player> Player);
        void showPlayerHand(std::unique_ptr<Player> Player) const;//use display class
        //void hidePlayerHand(std::unique_ptr<Player> Player) const; //unsure
        int getAnte() const;
        void setAnte();

        void subtractFromPlayer(std::unique_ptr<Player> Player);
        
        void addToPot(std::unique_ptr<Player> Player);
        //void removeFromPot(std::unique_ptr<Player> Player);
        //void splitPot(std::vector<std::unique_ptr<Player>> Tie);
        
        void compareScore(std::vector<std::unique_ptr<Card>> Hand) const;

        void winner(std::vector<std::unique_ptr<Player>> Table);
};


#endif