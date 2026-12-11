// HumanPlayer.h - non-bot player controlled by user input..
/*CSCE 306: OOP Software Development
*  Group 4
*  Professor: Dr.Kim
*  Contributors: Ryoto Murachi
*  Start Date: 10/13/2026
*  CurDate: 11/28/2026
*/
#pragma once
#include "Player.h"

class HumanPlayer : public Player {
public:
    explicit HumanPlayer(const std::string& name);

    // Shows hints (hand strength, opponents' chips), then the user decides:
    // check / call / raise / fold / quit. Bluffing is up to the user.
    Action chooseAction(const StateGame& state) override;

protected:
    int decideRaiseAmount(const StateGame& state) override;

private:
    static const char* strengthLabel(double strength);
};