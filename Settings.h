/*CSCE 306: OO Software Development
*  Group 4
*  Contributors: Michael Gergen
*  Start Date: 10/14/2026
*  CurDate: 10/14/2026
*/

#ifndef SETTINGS_H
#define SETTINGS_H

#include <string>
#include <vector>
using namespace std;

class Settings {
    private:
    int players_;
    string playerName_;
    int aiDifficulty_;
    int startingChips_;

    public:

    //getters
    int getPlayers() const;
    string getPlayerName() const;
    int getAiDifficulty() const;
    int getStartingChips() const;

    //constructor
    Settings(); 
    //setters
    void setPlayers(int players);
    void setPlayerName(string name);
    void setAiDifficulty(int aiDifficulty);
    void setStartingChips(int chips);

    

    void play(); // ran from startmenu to change pregame stats

    int askChoice(
        const std::string& question,
        const std::vector<std::string>& options);   // standard pattern for handling console user interaction
};

#endif