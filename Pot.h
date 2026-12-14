//Michael Gergen

#ifndef POT_H
#define POT_H
#include <vector>

class Player;

class Pot{
    private:
    int amount_;
    // int currentChips_;
    // int endingChips_;

    public:
    Pot();

    int getPot(); //used by game to retrieve amount
    void setPot(int amount); //used in case something goes wrong or resetting pot to 0

    void addToPot(int amount);
    void removeFromPot(int amount);
    

    void payout(Player* winner);
    
    
    
    // int getCurrentChips();
    // int getEndingChips();
    void splitPot(std::vector<Player*>& winners);
};

#endif
