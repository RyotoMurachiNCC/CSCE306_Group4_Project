//Kacper Surowiak
#include "Table.h"
#include "CardScore.h"
#include "HumanPlayer.h"

#include <iostream>
#include <limits>

Table::Table(Pot& pot, StartMenu& menu, Deck& deck)
    : currentPlayer_(0), currentMinBet_(0),
      pot_(&pot), menu_(&menu), deck_(&deck), quit_(false) {}

int Table::clampCurrPlayer_(int currentPlayer) {     //goes back to 0 after the last player
    if (order.empty()) return 0;
    return currentPlayer % static_cast<int>(order.size());
}

bool Table::runStartMenu() {                         //runs the startmenu class
    return menu_->play();
}

void Table::assignPosition(Player* player) {
    if (player == nullptr) return;
    order.push_back(player);
}

void Table::removePosition(Player* player) {         //when a player has no chips left
    for (int i = 0; i < static_cast<int>(order.size()); i++) {
        if (order[i] == player) {
            order.erase(order.begin() + i);
            return;
        }
    }
}

int Table::getCurr() const {
    return currentPlayer_;
}

void Table::setCurr(int currentPlayer) {
    currentPlayer_ = clampCurrPlayer_(currentPlayer);
}

void Table::initialAnteTurn(int ante) {
    for (int i = 0; i < static_cast<int>(order.size()); i++) {
        const int paid = order[i]->payAnte(ante);
        handBet_[i] += paid;
        addToPot(paid);
    }
}

int Table::playersInHand() const {
    int count = 0;
    for (bool in : inHand_) if (in) count++;
    return count;
}

StateGame Table::buildState(int player) const {
    StateGame state;
    state.pot = pot_->getPot();
    state.amountToCall = currentMinBet_ - currentBetInPot_[player];
    state.minRaise = 10;
    state.communityCards = river;
    for (int j = 0; j < static_cast<int>(order.size()); j++) {
        if (j == player || !inHand_[j]) continue;
        state.opponentChips.push_back(order[j]->getPoints());
        state.opponentStatus.push_back(order[j]->getStatus());
    }
    return state;
}

void Table::orderTurn() {                            //the betting round
    const int n = static_cast<int>(order.size());
    currentBetInPot_.assign(n, 0);
    currentMinBet_ = 0;

    std::vector<bool> needsToAct(n, false);
    int canBet = 0;
    for (int i = 0; i < n; i++) {
        needsToAct[i] = inHand_[i] && order[i]->hasChips();
        if (needsToAct[i]) canBet++;
    }
    if (canBet <= 1) return;   //everyone else is all-in: no one left to bet against

    //runs until every player has called or checked, or there is one player left
    bool someoneActed = true;
    while (someoneActed && !quit_ && playersInHand() > 1) {
        someoneActed = false;
        for (int i = 0; i < n && !quit_ && playersInHand() > 1; i++) {
            if (!needsToAct[i]) continue;
            setCurr(i);
            const int betBefore = currentMinBet_;
            takeTurn();
            needsToAct[i] = false;
            someoneActed = true;

            //a raise means everyone else still in the hand must act again
            if (currentMinBet_ > betBefore) {
                for (int j = 0; j < n; j++)
                    if (j != i && inHand_[j] && order[j]->hasChips()) needsToAct[j] = true;
            }
        }
    }
}

void Table::takeTurn() {
    const int i = currentPlayer_;
    while (true) {
        StateGame state = buildState(i);
        Action action = order[i]->chooseAction(state);   //human or bot decides

        switch (action) {
            case Action::Fold:
                if (!fold(i)) continue;                   //the user changed their mind: choose again
                return;
            case Action::Call:  call(i);         return;
            case Action::Raise: raise(i, state); return;
            case Action::Check: check(i);        return;
            case Action::Quit:
                quit_ = true;
                std::cout << order[i]->getName() << " quits\n";
                return;
        }
        return;
    }
}

bool Table::fold(int player) {
    //only the user is asked to confirm; bots just fold
    if (dynamic_cast<HumanPlayer*>(order[player]) != nullptr) {
        int choice = 0;
        while (choice < 1 || choice > 2) {
            std::cout << "Are you sure?: (1)Yes, (2)No\n";
            if (!(std::cin >> choice)) {                 //not a number, or the input ended
                if (std::cin.eof()) return true;
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                choice = 0;
            }
            if (choice < 1 || choice > 2) {
                std::cout << "Use numbers 1 or 2\n";
            }
        }
        if (choice == 2) return false;
    }
    inHand_[player] = false;
    std::cout << order[player]->getName() << " folds\n";
    return true;
}

void Table::call(int player) {
    const int currentBet = currentMinBet_ - currentBetInPot_[player];
    const int paid = subtractFromPlayer(order[player], currentBet);
    currentBetInPot_[player] += paid;
    handBet_[player] += paid;
    addToPot(paid);
    std::cout << order[player]->getName() << " calls " << paid
              << "  (pot " << pot_->getPot() << ")\n";
}

void Table::raise(int player, const StateGame& state) {   //raise the bet
    const int paid = subtractFromPlayer(order[player], order[player]->chooseRaiseAmount(state));
    currentBetInPot_[player] += paid;
    handBet_[player] += paid;
    addToPot(paid);
    if (currentBetInPot_[player] > currentMinBet_) setMinBet(currentBetInPot_[player]);
    std::cout << order[player]->getName() << " raises to " << currentBetInPot_[player]
              << "  (pot " << pot_->getPot() << ")\n";
}

void Table::check(int player) {                      //the bet hasn't been raised: add 0 to the pot
    std::cout << order[player]->getName() << " checks\n";
}

Card Table::drawCard() {
    return deck_->DrawCard();
}

void Table::dealCardToPlayer(Player* player) {
    player->receiveCard(drawCard());
}

void Table::showPlayerHand(Player* player) const {
    const bool isUser = dynamic_cast<HumanPlayer*>(player) != nullptr;
    display_.showHand(player->getHand(), isUser ? "Your Hand" : player->getName() + "'s Hand");
}

void Table::hidePlayerHand(Player* player) const {
    display_.flipHand(player->getHand());
}

int Table::getMinBet() const {                       //when a player calls
    return currentMinBet_;
}

void Table::setMinBet(int raise) {                   //when a player raises
    currentMinBet_ = raise;
}

int Table::subtractFromPlayer(Player* player, int chips) {
    return player->bet(chips);
}

void Table::addToPot(int chips) {
    pot_->addToPot(chips);
}

std::vector<Player*> Table::compareScore() const {
    std::vector<Player*> stillIn;
    for (int i = 0; i < static_cast<int>(order.size()); i++)
        if (inHand_[i]) stillIn.push_back(order[i]);
    if (stillIn.size() <= 1) return stillIn;          //everyone else folded
    return CardScore::findWinners(stillIn, river);
}

void Table::winner() {
    const int n = static_cast<int>(order.size());

    //showdown: show every hand still in
    if (playersInHand() > 1) {
        std::cout << "\n--- Showdown ---\n";
        for (int i = 0; i < n; i++) {
            if (!inHand_[i]) continue;
            CardScore score(order[i]->getHand(), river);
            std::cout << order[i]->getName() << ": " << score.getName() << '\n';
            if (dynamic_cast<HumanPlayer*>(order[i]) == nullptr) showPlayerHand(order[i]);
        }
    }
    std::cout << '\n';

    //side pots: a player who went all-in can only win what they matched from each opponent.
    //Each "level" is one all-in amount; the pot is split into layers between the levels.
    std::vector<int> levels;
    for (int i = 0; i < n; i++) {
        if (!inHand_[i]) continue;
        bool seen = false;
        for (int l : levels) if (l == handBet_[i]) seen = true;
        if (!seen) levels.push_back(handBet_[i]);
    }
    for (int a = 0; a < static_cast<int>(levels.size()); a++)      //sort small to large
        for (int b = a + 1; b < static_cast<int>(levels.size()); b++)
            if (levels[b] < levels[a]) { int t = levels[a]; levels[a] = levels[b]; levels[b] = t; }

    int previous = 0;
    for (int k = 0; k < static_cast<int>(levels.size()); k++) {
        const int level = levels[k];
        int layer = 0;                                    //chips in this layer, from everyone (folded too)
        for (int i = 0; i < n; i++) {
            const int upToLevel = handBet_[i] < level ? handBet_[i] : level;
            const int upToPrevious = handBet_[i] < previous ? handBet_[i] : previous;
            layer += upToLevel - upToPrevious;
        }
        if (k == static_cast<int>(levels.size()) - 1) layer = pot_->getPot();   //last layer takes what is left

        std::vector<Player*> eligible;                    //players still in who matched this level
        for (int i = 0; i < n; i++)
            if (inHand_[i] && handBet_[i] >= level) eligible.push_back(order[i]);

        tiedPlayers = eligible.size() > 1 ? CardScore::findWinners(eligible, river) : eligible;

        Pot layerPot;
        layerPot.addToPot(layer);
        pot_->removeFromPot(layer);
        if (tiedPlayers.size() == 1) layerPot.payout(tiedPlayers[0]);
        else layerPot.splitPot(tiedPlayers);

        if (layer > 0) {
            std::cout << (k == 0 ? "Main pot" : "Side pot") << " (" << layer << "): ";
            for (int w = 0; w < static_cast<int>(tiedPlayers.size()); w++)
                std::cout << (w ? ", " : "") << tiedPlayers[w]->getName();
            std::cout << " wins!\n";
        }
        previous = level;
    }

    std::cout << '\n';
    for (Player* p : order) std::cout << p->getStatus() << '\n';
}

bool Table::playHand() {
    const int n = static_cast<int>(order.size());
    inHand_.assign(n, true);
    handBet_.assign(n, 0);
    river.clear();
    quit_ = false;

    std::cout << "\n========== New hand ==========\n";
    for (Player* p : order) p->clearHand();
    initialAnteTurn(10);

    //a fresh, shuffled 52-card deck every hand
    *deck_ = Deck();
    deck_->Shuffle();
    for (int card = 0; card < 2; card++)
        for (Player* p : order) dealCardToPlayer(p);

    const char* roundNames[] = {"Pre-flop", "Flop", "Turn", "River"};
    const int cardsToDeal[] = {0, 3, 1, 1};

    for (int round = 0; round < 4 && !quit_ && playersInHand() > 1; round++) {
        for (int c = 0; c < cardsToDeal[round]; c++) river.push_back(drawCard());

        std::cout << "\n--- " << roundNames[round] << " ---\n";
        if (river.empty()) display_.flipTable();
        else display_.showTable(river, static_cast<int>(river.size()));

        for (int i = 0; i < n; i++)                  //show the user's own cards
            if (inHand_[i] && dynamic_cast<HumanPlayer*>(order[i]) != nullptr)
                showPlayerHand(order[i]);

        orderTurn();
    }

    if (quit_) return false;
    winner();
    return true;
}
