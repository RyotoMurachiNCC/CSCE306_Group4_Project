// Player.h -interface class for all players.
/*CSCE 306: OOP Software Development
*  Group 4
*  Professor: Dr.Kim
*  Contributors: Ryoto Murachi
*  Start Date: 10/13/2026
*  CurDate: 11/28/2026
*/
#pragma once
#include <string>
#include <vector>
#include "katie.h"
#include "Types.h"

// Hand strength info. Categories follow CardScore (charter "Scoring Cards").
struct HandInfo {
    int category = 0; // 0 High Card ... 8 Straight Flush, 9 Royal Flush
    std::string name; // "High Card", "Pair", "Two Pair", "Three of a Kind", "Straight", "Flush", "Full House", "Four of a Kind", "Straight Flush", "Royal Flush"
    double strength = 0.0; // 0.0 (very weak) .. 1.0 (very strong)
    bool flushDraw = false; // 4 cards of one suit //flop / turn only
    bool straightDraw = false; // 4 ranks in a row //flop / turn only
};

class Player {
public:
    // Rules from the team charter.
    static constexpr int kHandSize = 2; // Texas Hold'em: 2 hole cards
    static constexpr int kMaxCommunity = 5; // flop 3 + turn 1 + river 1
    static constexpr int kMinStartingChips = 100;
    static constexpr int kMaxStartingChips = 5000;
    static constexpr int kMaxNameLength = 16;

    explicit Player(const std::string& name);
    virtual ~Player() = default;

    // Each kind of player decides its move differently (polymorphism).
    virtual Action chooseAction(const StateGame& state) = 0;

    // Called by Table right after chooseAction() returned Action::Raise.
    // Returns the TOTAL chips to put in now.
    int chooseRaiseAmount(const StateGame& state);

    virtual void startingBalance(int chips); // clamped to 100..5000
    int  bet(int amount); // returns the amount actually bet

    int  payAnte(int ante); // charter: everyone puts in a small buy-in
    // A player may raise once in EACH round. The round is detected from the
    // number of community cards, so raising works again after every new card.
    static int bettingRound(const StateGame& state);  // 0 pre-flop .. 3 river
    bool hasRaisedThisRound(const StateGame& state) const;
    void startNewRound();
    void addPoints(int chips);
    bool receiveCard(const Card& card); // false if the hand already has 2 cards
    void clearHand();
    bool hasChips() const;

    int getPoints() const;
    const std::string& getName() const;
    const std::vector<Card>& getHand() const;

    // One-line summary for Display / the table
    virtual std::string getStatus() const;

    // Evaluate the 2 hole cards together with the community cards.
    HandInfo evaluateHand(const StateGame& state) const;

protected:
    virtual int decideRaiseAmount(const StateGame& state) = 0;

    bool canCheck(const StateGame& state) const;
    bool canRaise(const StateGame& state) const; // has chips and has not raised yet
    int  minRaiseTotal(const StateGame& state) const;
    int  maxRaiseTotal() const;

private:
    static std::string cleanName(const std::string& name);

    int points_;
    std::vector<Card> hand_;
    std::string playerName_;
    int raisedInRound_; // betting round of the last raise, -1 = none
};