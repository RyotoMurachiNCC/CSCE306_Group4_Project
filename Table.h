//Kacper Surowiak
#include <iostream>
#include <string>
#include <vector>
#include <memory>
//#include "CardScore.h"
#include "Player.h"

#include <limits>
#include <algorithm>
#include "StartMenu.h"
#include "Pot.h"
#include "Display.h"
#include "katie.h"

#ifndef TABLE_H
#define TABLE_H

class Table {
    private:

        //int totalGames_; //to determine who goes first after first game is finished
        //int firstPlayer_; //was for blinds but idk now
        //int pot; //pot stuff stored in an object, use .getPot() to access it
        std::vector<std::unique_ptr<Card>> river; //switch int with Cards class once you get it
        std::vector<std::unique_ptr<Player>> order; //keeps track of player order
        int currentPlayer_; //increment which keeps track of the current Player, if increment were to exceed 3, it goes back to 0
        int currentMinBet_;

        std::vector<std::unique_ptr<Player>> tiedPlayers;

        Pot* pot_;
        StartMenu* menu_;
        Deck* deck_;

        int actype;

    public:

        explicit Table(Pot& pot, StartMenu& menu, Deck& deck);    

        int clampCurrPlayer_();
            
        void runStartMenu();

        void assignPosition(Player);
        void removePosition(); //due to the nature of vector.erase() we will get rid of the current player if they fold
        
        //int getCurr(int currentPlayer);
        void setCurr(int currentPlayer);

        void initialBetTurn(); //all players will give a blind bet into the pot
        void orderTurn(std::vector<std::unique_ptr<Player>> currPlayer); //betting round
        void takeTurn(std::unique_ptr<Player> Player); //added
        //^^player class^^
        //vv Card and Pot classes vv
        std::unique_ptr<Card> drawCard(); //used in deal function to get a card from the deck
        void dealCardToPlayer(std::unique_ptr<Player> Player);
        void showPlayerHand(std::unique_ptr<Player> Player) const;//use display class
        //void hidePlayerHand(std::unique_ptr<Player> Player) const; //unsure
        int getMinBet() const;
        void setMinBet();

        void subtractFromPlayer(std::unique_ptr<Player> Player);
        
        void addToPot(std::unique_ptr<Player> Player);
        //void removeFromPot(std::unique_ptr<Player> Player);
        //void splitPot(std::vector<std::unique_ptr<Player>> Tie);
        
        void compareScore(std::vector<std::unique_ptr<Card>> Hand) const;

        void winner(std::vector<std::unique_ptr<Player>> Table);


        friend int action();
        friend bool fold();
        friend void call();
        friend void raise();
        friend void check(); 
};


#endif