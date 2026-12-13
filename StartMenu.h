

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

    //etc
    int askChoice(
        const std::string& question,
        const std::vector<std::string>& options);   // standard pattern for handling console user interaction
    void play();

    //friend int readInt(int lo, int hi);
    //startmenu includes settings so we get this function
};



#endif