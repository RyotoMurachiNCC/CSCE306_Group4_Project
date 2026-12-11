/*CSCE 306: OO Software Development
*  Group 4
*  Contributors: Michael Gergen
*  Start Date: 10/14/2026
*  CurDate: 10/14/2026
*/
#include "StartMenu.h"
#include "Settings.h"

#include <iostream>
#include <string>
#include <limits>
#include <vector>

int readInt(int lo, int hi) {
    int value;
    while (true) {
        if (std::cin >> value && value >= lo && value <= hi) {
            return value;
        }
        std::cin.clear();   // clear the error if they typed something that isn't a number
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // clear out all characters 
        std::cout << "  Please enter a number from " << lo << " to " << hi << ": ";
    }
}

//constructor
StartMenu::StartMenu(){

}

int StartMenu::askChoice(const std::string& question, const std::vector<std::string>& options) {
    std::cout << question << '\n';
    for (std::size_t i = 0; i < options.size(); ++i) {
        std::cout << "    " << i + 1 << ") " << options[i] << '\n';
    }
    std::cout << "  > ";
    return readInt(1, static_cast<int>(options.size()));
}

int StartMenu::getNumPlayers() const{
    return settings.getPlayers();
}
int StartMenu::getStartingChips() const{
    return settings.getStartingChips();
}
std::string StartMenu::getPlayerName() const{
    return settings.getPlayerName();
}
int StartMenu::getAiDifficulty() const{
    return settings.getAiDifficulty();
}

void StartMenu::play() {
    
    std::cout << "Welcome to Texas Hold'em!\n"
    << "Rules:\n"
    << "- Every Player is dealt a 2-card hand from a shuffled deck of cards.\n"
    << "- Players take turns betting or folding. This increases the pot.\n"
    << "- Betting takes place at the start, as well as when new cards are introduced.\n"
    << "- Flop: 3 cards, Turn: 4 cards, River: 5 cards.\n"
    << "- The winner of the pot is based on whoever has the best 5-card hand.\n"
    << "- The true winner of the game is the last person standing.\n" << std::endl;

    bool questionnaire = true;
    int option;
    while (questionnaire) {
        option = askChoice("Please enter an option:", {
            "Start Game",
            "Settings",
            "Quit"});
    
    switch (option) {
        case 1: {
            std::cout << "Starting Game...\n";
            questionnaire = false;
            break;
        }
        case 2: {
            settings.play();
            break;
        }
        case 3: {
            std::cout << "Quitting...\n";
            //safely destruct startmenu object...?
            questionnaire = false;
            break;
        }
        default: {
            std::cout << "if you read this something went very wrong\n";
            break;
        }
    }
}

}