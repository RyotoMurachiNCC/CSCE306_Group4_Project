/*CSCE 306: OO Software Development
*  Group 4
*  Contributors: Michael Gergen
*  Start Date: 10/14/2026
*  CurDate: 10/14/2026
*/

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
    amount_ = amount;
}
// int Pot::getCurrentChips(){
//     return currentChips_;
// }
// int Pot::getEndingChips(){
//     return endingChips_;
// }

void Pot::addToPot(int amount){
    amount_ += amount;
}

void Pot::removeFromPot(int amount){
    amount_ -= amount;
}



void Pot::payout(std::vector<Player*>& winners){
    //splits the pot evenly among winners
    int numWinners = winners.size();
    if(numWinners > 0){
        int payoutAmount = amount_ / numWinners;
        // for(Player& winner : winners){
        //     winner.addPoints(payoutAmount);
        // }
    }
}