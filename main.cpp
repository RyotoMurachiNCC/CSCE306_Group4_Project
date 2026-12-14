// main.cpp
// CSCE 306 - Group 4

#include <iostream>
#include <limits>
#include <memory>
#include <string>
#include <vector>

#include "BotPlayer.h"
#include "HumanPlayer.h"
#include "Pot.h"
#include "StartMenu.h"
#include "Table.h"
#include "katie.h"

#ifdef _WIN32
// Only the one Windows function we need. Including all of <windows.h> clashes
// with "using namespace std;" in katie.h (two different "byte" types).
extern "C" __declspec(dllimport) int __stdcall SetConsoleOutputCP(unsigned int codePage);
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);   // 65001 = UTF-8: show ┌─┐ and ♠♥♦♣ correctly
#endif

    // Start menu and settings (Start Game / Settings / Quit)
    StartMenu menu;
    Pot pot;
    Deck deck;
    Table table(pot, menu, deck);
    if (!table.runStartMenu()) return 0;   // the user chose Quit

    // the user, then the bots (1 vs 1 or 1 vs many)
    std::vector<std::unique_ptr<Player>> players;
    players.push_back(std::make_unique<HumanPlayer>(menu.getPlayerName()));
    for (int b = 1; b <= menu.getNumPlayers(); ++b)
        players.push_back(std::make_unique<BotPlayer>("Bot" + std::to_string(b), menu.getAiDifficulty(b - 1)));   // each bot has its own level

    // Starting chips (bots scale them by difficulty) and seats at the table
    for (auto& p : players) {
        p->startingBalance(menu.getStartingChips());
        table.assignPosition(p.get());
    }

    std::cout << "\nPlayers at the table:\n";
    for (auto& p : players) std::cout << "  " << p->getStatus() << '\n';

    // Play hands until the user quits, goes broke, or is the last one left
    while (table.playHand()) {
        // remove bots with no chips left
        for (int i = static_cast<int>(players.size()) - 1; i >= 1; --i) {
            if (!players[i]->hasChips()) {
                std::cout << players[i]->getName() << " is out of chips.\n";
                table.removePosition(players[i].get());
                players.erase(players.begin() + i);
            }
        }

        if (!players[0]->hasChips()) {
            std::cout << "\nGame over: you have no chips left.\n";
            break;
        }
        if (players.size() == 1) {
            std::cout << "\nYou are the last player standing. You win the game!\n";
            break;
        }

        // another hand?
        std::cout << "\nPlay another hand? (y/n) > ";
        char answer = 'n';
        if (!(std::cin >> answer)) break;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        if (answer != 'y' && answer != 'Y') break;
    }

    // Final chip counts
    std::cout << "\n===== Final chips =====\n";
    for (auto& p : players) std::cout << "  " << p->getStatus() << '\n';
    std::cout << "Thanks for playing!\n";
    return 0;
}