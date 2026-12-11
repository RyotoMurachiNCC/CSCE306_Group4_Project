// display_demo.cpp
/*CSCE 306: OOP Software Development
*  Group 4
*  Professor: Dr.Kim
*  Contributors: Ryoto Murachi
*  Start Date: 12/04/2026
*  CurDate: 12/06/2026
*/
// PLACEHOLDER: demo program to test Display together with Player.
// Replace with the real game loop (Table) later.
// Build: g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp demo/display_demo.cpp -o display_demo
#include <iostream>
#include "BotPlayer.h"
#include "Display.h"
#include "HumanPlayer.h"

int main() {
    Display display;

    // CHANGED: cards are made with Card(Suit, CardRank) - the UML Card - not {Suit, int}
    HumanPlayer you("Ryoto");
    you.receiveCard(Card(Suit::Spades, CardRank::Ace));
    you.receiveCard(Card(Suit::Hearts, CardRank::Ten));

    BotPlayer bot("Bot1", Difficulty::Hard);
    bot.receiveCard(Card(Suit::Clubs, CardRank::Seven));
    bot.receiveCard(Card(Suit::Diamonds, CardRank::Seven));

    std::vector<Card> river = {
        Card(Suit::Diamonds, CardRank::King), Card(Suit::Clubs, CardRank::Seven),
        Card(Suit::Hearts, CardRank::Two),    Card(Suit::Spades, CardRank::Queen),
        Card(Suit::Diamonds, CardRank::Ten)
    };

    std::cout << "=== Pre-flop ===\n";
    display.flipTable();
    display.showHand(you.getHand());          // CHANGED: the hand now comes from Player::getHand()

    std::cout << "\n=== Flop ===\n";
    display.showTable(river, 3);

    std::cout << "\n=== Turn ===\n";
    display.showTable(river, 4);

    std::cout << "\n=== River ===\n";
    display.showTable(river, 5);
    display.showHand(you.getHand());

    std::cout << "\n=== Bot Player ===\n";
    display.flipHand(bot.getHand());

    std::cout << "\n=== Showdown ===\n";
    display.showHand(bot.getHand());
}
