

#include "Pot.h"
#include "Player.h"
#include <vector>

//constructor
Pot::Pot() : 
amount_(0)
// currentChips_(0),
// endingChips_(0)
{}

int Pot::getPot(){
    return amount_;
}

void Pot::setPot(int amount){
    //no negative numbers allowed
    if (amount <= 0) {
        amount = 0;
    }
    amount_ = amount;
}
// int Pot::getCurrentChips(){
//     return currentChips_;
// }
// int Pot::getEndingChips(){
//     return endingChips_;
// }

void Pot::addToPot(int amount){
    //check for negative value
    if (amount <= 0){
        return;
    }
        
    amount_ += amount;
}

//probably dont need this

void Pot::removeFromPot(int amount){
    //check if negative
    if (amount <= 0)
        return;
    //check if there's enough in the pot
    if (getPot() - amount < 0) {
        return;
    }
    //if these are good, subtract that amount
    amount_ -= amount;
}
//payout handles one-winner cases
void Pot::payout(Player* winner){
    //make sure there is a player to payout to
    if (winner == nullptr) {
        return;
    }
   //put money in players wallet
   winner -> addPoints(amount_);
   //reset the pot back to 0
   amount_= 0;
}

void Pot::splitPot(std::vector<Player*>& winners) {
    //splits are extremely rare but they still might happen.
    //get how many winners there are

    //todo null ptr check

    int numWinners = winners.size();
    if(numWinners > 0){
        //we will give each player their split pot amount, THEN wipe the pot
        int payoutAmount = amount_ / numWinners;
        int lilExtra = amount_ % numWinners;
        for(Player* winner : winners){
            winner -> addPoints(payoutAmount);
            if (lilExtra > 0) {
                winner -> addPoints(1);
                lilExtra -= 1;
            }
        }
        amount_ = 0;
    }


}