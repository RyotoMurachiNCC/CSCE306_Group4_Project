//Michael Gergen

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
        if (std::cin.eof()) return lo;   // input closed: stop asking instead of looping forever
        std::cin.clear();   // clear the error if they typed something that isn't a number
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // clear out all characters 
        std::cout << "  Please enter a number from " << lo << " to " << hi << ": ";
    }
}

// Constructor

Settings::Settings() : 
players_(1),
playerName_("Player 1"),
aiDifficulty_(1, 2),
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
    // one difficulty per bot: new bots copy the last bot's level
    const int last = aiDifficulty_.empty() ? 2 : aiDifficulty_.back();
    aiDifficulty_.resize(players, last);
}   

void Settings::setPlayerName(std::string name) {
    playerName_ = name;
}

void Settings::setStartingChips(int chips) {
    startingChips_ = chips;
}

void Settings::setAiDifficulty(int aiDifficulty) {
    for (int& level : aiDifficulty_) level = aiDifficulty;
}

void Settings::setAiDifficulty(int bot, int aiDifficulty) {
    if (bot >= 0 && bot < static_cast<int>(aiDifficulty_.size())) aiDifficulty_[bot] = aiDifficulty;
}

int Settings::getPlayers() const {
    return players_;
}
std::string Settings::getPlayerName() const {
    return playerName_;
}
int Settings::getAiDifficulty() const {
    return getAiDifficulty(0);
}

int Settings::getAiDifficulty(int bot) const {
    if (bot >= 0 && bot < static_cast<int>(aiDifficulty_.size())) return aiDifficulty_[bot];
    return aiDifficulty_.empty() ? 2 : aiDifficulty_.back();
}
int Settings::getStartingChips() const {
    return startingChips_;
}

void Settings::play() {
    bool display = true;
    do {
        std::cout << "-- Settings Menu --\n";
        std::cout << "Bots: " << getPlayers() 
        << " | Player Name: " << getPlayerName()
        << " | AI Difficulty:";
        for (int b = 0; b < getPlayers(); ++b) std::cout << " Bot" << b + 1 << "=" << getAiDifficulty(b);
        std::cout
        << " | Starting Chips: " << getStartingChips() 
        << "\n";
        
        int choice = askChoice("Please select an option:", {
            "Set number of bots", 
            "Set player name", 
            "Set AI difficulty", 
            "Set starting chips", 
            "Back to main menu"});

        switch (choice) {
            case 1: {
                std::cout << "How many bots? (1-3):\n";
                setPlayers(readInt(1, 3));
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
                for (int b = 0; b < getPlayers(); ++b) {
                    std::cout << "Difficulty for Bot" << b + 1 << "?\n";
                    setAiDifficulty(b, readInt(1, 5));
                }
                break;
            }
            case 4: {
                std::cout << "How many starting chips? (One Hundred to Five Thousand):\n";
                setStartingChips(readInt(100, 5000));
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