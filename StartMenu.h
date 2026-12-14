//Michael Gergen
#ifndef STARTMENU_H
#define STARTMENU_H

#include <string>
#include <vector>
#include <iostream>
#include "Settings.h"

class StartMenu {
    private:
    //variables
    Settings settings;
                                                                                            
    public:
    //constructor
    StartMenu();

    //getters
    int getNumPlayers() const;
    int getStartingChips() const;
    std::string getPlayerName() const;
    int getAiDifficulty() const;
    int getAiDifficulty(int bot) const; // bot = 0 for Bot1, 1 for Bot2, ...

    //etc
    int askChoice(
        const std::string& question,
        const std::vector<std::string>& options);  // standard pattern for handling console user interaction
    bool play();   // true = Start Game, false = Quit

    //friend int readInt(int lo, int hi);
    //startmenu includes settings so we get this function
};



#endif