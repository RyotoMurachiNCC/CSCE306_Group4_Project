//Michael Gergen
#include "StartMenu.h"
#include "Settings.h"

#include <iostream>
#include <string>
#include <limits>
#include <vector>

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
int StartMenu::getAiDifficulty(int bot) const{
    return settings.getAiDifficulty(bot);
}

bool StartMenu::play() {
    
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
            return true;
        }
        case 2: {
            settings.play();
            break;
        }
        case 3: {
            std::cout << "Quitting...\n";
            return false;
        }
        default: {
            std::cout << "if you read this something went very wrong\n";
            break;
        }
    }
}
    return false;
}