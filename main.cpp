// main.cpp - TEMPORARY entry point for the Texas Hold'em game.
// Assumes Table has:
//   void AssignPosition(Player* player);
//   void RemovePosition(Player* player);
//   bool playHand(Display& display);   // one full hand; false if the user quits

#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include "BotPlayer.h"
#include "Display.h"
#include "HumanPlayer.h"
#include "StartMenu.h"
#include "Table.h"

int main() {
    // 1. Start menu and settings
    StartMenu menu;
    if (!menu.play()) return 0;

    // 2. Players: the user, then the bots
    std::vector<std::unique_ptr<Player>> players;
    players.push_back(std::make_unique<HumanPlayer>(menu.getPlayerName()));
    for (int b = 1; b <= menu.getNumPlayers(); ++b)
        players.push_back(std::make_unique<BotPlayer>("Bot" + std::to_string(b), menu.getAiDifficulty()));

    // 3. Seat everyone at the table
    Table table;
    Display display;
    for (auto& p : players) {
        p->startingBalance(menu.getStartingChips());
        table.AssignPosition(p.get());
    }

    // 4. Play hands until the user quits, goes broke, or is the last one left
    while (table.playHand(display)) {
        for (int i = static_cast<int>(players.size()) - 1; i >= 1; --i) {
            if (!players[i]->hasChips()) {
                table.RemovePosition(players[i].get());
                players.erase(players.begin() + i);
            }
        }
        if (!players[0]->hasChips()) { std::cout << "Game over: you have no chips left.\n"; break; }
        if (players.size() == 1)     { std::cout << "You win the game!\n"; break; }
    }

    // 5. Final chip counts
    for (auto& p : players) std::cout << p->getStatus() << '\n';
    return 0;
}