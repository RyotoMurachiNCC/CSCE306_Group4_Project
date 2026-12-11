/*CSCE 306: OO Software Development
*  Group 4
*  Contributors: Michael Gergen
*  Start Date: 10/14/2026
*  CurDate: 10/14/2026
*/

#ifndef STARTMENU_H
#define STARTMENU_H

#include <string>
#include <vector>
#include "Settings.h"

class StartMenu {
    private:
    //variables
    //int players_;
    //int startingChips_;
    Settings settings;
    
    public:
    //constructor
    StartMenu();

    //getters
    int getNumPlayers() const;
    int getStartingChips() const;
    std::string getPlayerName() const;
    int getAiDifficulty() const;

    //etc
    int askChoice(
        const std::string& question,
        const std::vector<std::string>& options);   // standard pattern for handling console user interaction
    void play();
    
};

#endif