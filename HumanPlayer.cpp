// HumanPlayer.cpp - implementation for the HumanPlayer class.
/*CSCE 306: OOP Software Development
*  Group 4
*  Professor: Dr.Kim
*  Contributors: Ryoto Murachi
*  Start Date: 10/13/2026
*  CurDate: 12/04/2026
*/

#include "HumanPlayer.h"
#include <cctype>
#include <iostream>
#include <limits>

HumanPlayer::HumanPlayer(const std::string& name) : Player(name) {}

const char* HumanPlayer::strengthLabel(double strength) {
    if (strength < 0.30) return "Weak";
    if (strength < 0.60) return "Medium";
    return "Strong";
}

Action HumanPlayer::chooseAction(const StateGame& state) {
    const bool check = canCheck(state);
    const bool raise = canRaise(state);
    const HandInfo info = evaluateHand(state);

    // (Cards and table are drawn by the Display class.)
    std::cout << "\n--- " << getName() << "'s turn ---\n"
              << "Chips: " << getPoints()
              << " | Pot: " << state.pot
              << " | To call: " << state.amountToCall << "\n";

    if (!state.opponentStatus.empty()) {
        std::cout << "Opponents:\n";
        for (const std::string& line : state.opponentStatus) std::cout << "  " << line << "\n";
    } else if (!state.opponentChips.empty()) {
        std::cout << "Opponents' chips:";
        for (int chips : state.opponentChips) std::cout << ' ' << chips;
        std::cout << "\n";
    }

    std::cout << "Your hand: " << info.name
              << " (" << strengthLabel(info.strength) << ")";
    if (info.flushDraw) std::cout << " + flush draw";
    if (info.straightDraw) std::cout << " + straight draw";
    std::cout << "\n";

    if (!check && info.strength < 0.30 && !info.flushDraw && !info.straightDraw)
        std::cout << "Tip: your hand is weak. Folding may be wise (or try a bluff!).\n";
    if (hasRaisedThisRound(state))
        std::cout << "(You already raised this round.)\n";

    std::cout << "Choose: " << (check ? "(K)Check " : "(C)Call ");
    if (raise) std::cout << "(R)Raise ";
    std::cout << "(F)Fold (Q)Quit > ";

    while (true) {
        char input;
        if (!(std::cin >> input)) return Action::Quit;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (std::toupper(static_cast<unsigned char>(input))) {
            case 'F': return Action::Fold;
            case 'Q': return Action::Quit;
            case 'K': if (check) return Action::Check; break;
            case 'C': if (!check) return Action::Call;  break;
            case 'R': if (raise) return Action::Raise; break;
            default: break;
        }
        std::cout << "Invalid choice, try again > ";
    }
}

int HumanPlayer::decideRaiseAmount(const StateGame& state) {
    const int low = minRaiseTotal(state);
    const int high = maxRaiseTotal();

    std::cout << "Raise to how many chips? (" << low << " - " << high
              << ", " << high << " = all-in) > ";
    while (true) {
        int amount;
        if (std::cin >> amount && amount >= low && amount <= high) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return amount;
        }
        if(std::cin.eof()) return low;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Enter a number from " << low << " to " << high << " > ";
    }
}