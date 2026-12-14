//Michael Gergen
#ifndef SETTINGS_H
#define SETTINGS_H

#include <iostream>
#include <string>
#include <vector>

class Settings {
    private:
    int players_;
    std::string playerName_;
    std::vector<int> aiDifficulty_; // one difficulty per bot (1 Beginner ... 5 Expert)
    int startingChips_;
    public:

    //getters
    int getPlayers() const;
    std::string getPlayerName() const;
    int getAiDifficulty() const; // the first bot's difficulty
    int getAiDifficulty(int bot) const;  // bot = 0 for Bot1, 1 for Bot2, ...
    int getStartingChips() const;

    //constructor
    Settings(); 
    //setters
    void setPlayers(int players);
    void setPlayerName(std::string name);
    void setAiDifficulty(int aiDifficulty); // the same level for every bot
    void setAiDifficulty(int bot, int aiDifficulty); // one bot only
    void setStartingChips(int chips);

    void play(); // ran from startmenu to change pregame stats

    int askChoice(
        const std::string& question,
        const std::vector<std::string>& options); // standard pattern for handling console user interaction
    
};

//startmenu needs this, startmenu also calls settings, so it has access to this function.
//not sure if scope is correct for the rest of the classes involved (should be private to them)
int readInt(int lo, int hi);


#endif

//make my own file to run simulated stuff