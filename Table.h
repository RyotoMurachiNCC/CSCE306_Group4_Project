//Kacper Surowiak
#ifndef TABLE_H
#define TABLE_H

#include <iostream>
#include <string>
#include <vector>

#include "Player.h"
#include "StartMenu.h"
#include "Pot.h"
#include "Display.h"
#include "katie.h"

class Table {
    private:
        std::vector<Card> river;  //community cards (flop 3, turn 1, river 1)
        std::vector<Player*> order; //keeps track of player order (main owns the players)
        std::vector<bool> inHand_; //false once a player folds this hand
        std::vector<int> currentBetInPot_; //tracks how much each player has bet this betting round
        std::vector<int> handBet_; //how much each player has put in during the whole hand (for side pots)
        int currentPlayer_; //whose turn it is
        int currentMinBet_; //the highest bet this round: everyone must match it to stay in

        std::vector<Player*> tiedPlayers; //winners of a split pot

        Pot* pot_;
        StartMenu* menu_;
        Deck* deck_;
        Display display_;

        bool quit_; //true when the user chooses Quit

        //what each player does after chooseAction()
        bool fold(int player); //asks the user "Are you sure?"; bots always fold
        void call(int player);
        void raise(int player, const StateGame& state);
        void check(int player);

        StateGame buildState(int player) const; //what a player can see on its turn
        int playersInHand() const;

    public:

        explicit Table(Pot& pot, StartMenu& menu, Deck& deck);

        int clampCurrPlayer_(int currentPlayer);

        bool runStartMenu(); //false if the user chose Quit

        void assignPosition(Player* player);
        void removePosition(Player* player); //removes a player with no chips left (not on fold)

        int getCurr() const;
        void setCurr(int currentPlayer);

        void initialAnteTurn(int ante); //all players put an ante into the pot
        void orderTurn(); //betting round
        void takeTurn(); //the current player acts once

        Card drawCard(); //gets a card from the deck
        void dealCardToPlayer(Player* player);
        void showPlayerHand(Player* player) const; //uses the Display class
        void hidePlayerHand(Player* player) const;

        int getMinBet() const;
        void setMinBet(int raise);

        int subtractFromPlayer(Player* player, int chips); //returns the chips actually taken
        void addToPot(int chips);

        std::vector<Player*> compareScore() const; //uses CardScore
        void winner();

        bool playHand(); //plays one full hand; false if the user quits
};

#endif
