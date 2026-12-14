//Kacper Surowiak
#include "Action.h"

std::string actionName(Action action) {
    switch (action) {
        case Action::Fold:  return "Fold";
        case Action::Call:  return "Call";
        case Action::Raise: return "Raise";
        case Action::Check: return "Check";
        case Action::Quit:  return "Quit";
    }
    return "Unknown";
}

bool isLegalAction(Action action, const StateGame& state) {
    switch (action) {
        case Action::Check: return state.amountToCall == 0; // nothing has been bet yet
        case Action::Call:  return state.amountToCall > 0; // someone has bet
        case Action::Fold:
        case Action::Raise:
        case Action::Quit:  return true;
    }
    return false;
}
