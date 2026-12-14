//Kacper Surowiak
#ifndef ACTION_H
#define ACTION_H
 
#include <string>
#include <vector>
#include "katie.h"
 
// What a player can do on their turn (charter: check, bet/raise, call, fold, quit).
enum class Action { Fold, Call, Raise, Check, Quit };
 
// What a player can see on their turn. The Table fills this in and passes it
// to chooseAction(). (It lives here, not in Table.h, because Player.h needs it
// and Table.h already includes Player.h.)
struct StateGame {
    int pot = 0; // chips in the pot
    int amountToCall = 0; // chips needed to stay in the hand
    int minRaise = 0; // smallest raise on top of the call
    std::vector<Card> communityCards; // 0 (pre-flop), 3 (flop), 4 (turn), 5 (river)
    std::vector<int> opponentChips; // chips of each opponent still in the hand
    std::vector<std::string> opponentStatus; // each opponent's getStatus()
};
 
// "Fold", "Call", "Raise", "Check" or "Quit"
std::string actionName(Action action);
 
// Check only when there is nothing to call,
// Call only when there is something to call. Fold, Raise and Quit are always allowed here
// (Player itself checks whether a raise is still possible this round).
bool isLegalAction(Action action, const StateGame& state);
 
#endif
 
