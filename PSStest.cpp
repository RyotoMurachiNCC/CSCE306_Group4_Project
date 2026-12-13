//tester for pot, settings, startmenu

#include "Pot.h"
#include "StartMenu.h"
#include "Settings.h"

#include <iostream>

int passed = 0;
int failed = 0;

    // Prints PASS or FAIL for one test and keeps count.
void check (bool condition, const std::string& description) {
  if (condition) {
    std::cout << "  PASS: " << description << '\n';
    ++passed;
  } else {
    std::cout << "  FAIL: " << description << '\n';
    ++failed;
  }
};

int main() {
    StartMenu startMenu;
    Pot pot;

    std::cout << "-----Pot Settings StartMenu Test-----" << std::endl;

    std::cout << "Section 1: Pot" << std::endl;
    check(pot.getPot() == 0, "pot is created and starts with 0 amount");
    pot.addToPot(10);
    check(pot.getPot() == 10, "addToPot works");
    pot.removeFromPot(5);
    check(pot.getPot() == 5, "removeFromPot works");
    pot.setPot(100);
    check(pot.getPot() == 100, "setPot works");

    std::cout << "Section 2: StartMenu" << std::endl;
    check(startMenu.getNumPlayers() == 4, "default constructor: getNumPlayers defaults 4");
    check(startMenu.getPlayerName() == "Player 1", "default constructor: getPlayerName()");
    check(startMenu.getAiDifficulty() == 2, "default constructor: etAiDifficulty() == 2");
    check(startMenu.getStartingChips() == 100, "default constructor: getStartingChips() == 100");
    std::cout << "Menu Test" << std::endl;
    startMenu.play();

}