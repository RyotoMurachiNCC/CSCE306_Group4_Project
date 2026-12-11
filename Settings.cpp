/*CSCE 306: OO Software Development
*  Group 4
*  Contributors: Michael Gergen
*  Start Date: 10/14/2026
*  CurDate: 10/14/2026
*/

#include "Settings.h"

#include <iostream>
#include <string>
#include <limits>
#include <vector>

// Reads a whole number from lo to hi. Re-asks until the input is valid.
//borrowed code thank you professor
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

// Constructor

Settings::Settings() : 
players_(4),
playerName_("Player 1"),
aiDifficulty_(3),
startingChips_(1000)
{}

int Settings::askChoice(const std::string& question, const std::vector<std::string>& options) {
    std::cout << question << '\n';
    for (std::size_t i = 0; i < options.size(); ++i) {
        std::cout << "    " << i + 1 << ") " << options[i] << '\n';
    }
    std::cout << "  > ";
    return readInt(1, static_cast<int>(options.size()));
}

void Settings::setPlayers(int players) {
    players_ = players;
}   

void Settings::setPlayerName(std::string name) {
    playerName_ = name;
}

void Settings::setStartingChips(int chips) {
    startingChips_ = chips;
}

void Settings::setAiDifficulty(int aiDifficulty) {
    aiDifficulty_ = aiDifficulty;
}

int Settings::getPlayers() const {
    return players_;
}
std::string Settings::getPlayerName() const {
    return playerName_;
}
int Settings::getAiDifficulty() const {
    return aiDifficulty_;
}
int Settings::getStartingChips() const {
    return startingChips_;
}

void Settings::play() {
    bool display = true;
    do {
        std::cout << "-- Settings Menu --\n";
        std::cout << "Players: " << getPlayers() 
        << " | Player Name: " << getPlayerName()
        << " | AI Difficulty: " << getAiDifficulty()
        << " | Starting Chips: " << getStartingChips() 
        << "\n";
        
        int choice = askChoice("Please select an option:", {
            "Set number of players", 
            "Set player name", 
            "Set AI difficulty", 
            "Set starting chips", 
            "Back to main menu"});

        switch (choice) {
            case 1: {
                std::cout << "How many players? (2-4):\n";
                setPlayers(readInt(2, 4));
                break;
            }
            case 2: {
            // no valid case checking for name yet
                std::string tempName;
                std::cout << "What's your name?\n";
                std::cin >> tempName;
                setPlayerName(tempName);
                break;
            }
            case 3: {
                std::cout << "Beginner = 1, Easy = 2, Normal = 3, Hard = 4, Expert = 5\n";
                std::cout << "Which AI difficulty?\n";
                setAiDifficulty(readInt(1, 5));
                break;
            }
            case 4: {
                std::cout << "How many starting chips? (One Hundred to One Million):\n";
                setStartingChips(readInt(100, 1000000));
                break;
            }
            case 5: {
                display = false;
                break;
            }
            default: {
                std::cout << "if you read this something went very wrong\n";
                break;
            }
        }


     } while (display);
    
}