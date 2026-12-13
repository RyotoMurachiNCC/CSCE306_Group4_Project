/*CSCE 306: OO Software Development
*  Group 4
*  Contributors: Michael Gergen
*  Start Date: 10/14/2026
*  CurDate: 10/14/2026
*/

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

    void payout(std::vector<Player*>& winner);
    void addToPot(int amount);
    void removeFromPot(int amount);
    int getPot();
    void setPot(int amount);
    // int getCurrentChips();
    // int getEndingChips();
    void splitPot(std::vector<Player*>& winners);
};

#endif
