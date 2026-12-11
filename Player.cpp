// Player.cpp - implementation for the base Player class.
/*CSCE 306: OOP Software Development
*  Group 4
*  Professor: Dr.Kim
*  Contributors: Ryoto Murachi
*  Start Date: 10/13/2026
*  CurDate: 11/29/2026
*/
#include "Player.h"

namespace {

int maxInt(int a, int b) { return (a > b) ? a : b; }
int minInt(int a, int b) { return (a < b) ? a : b; }

int clampInt(int value, int low, int high) {
    if (value < low) return low;
    if (value > high) return high;
    return value;
}

double clampDouble(double value, double low, double high) {
    if (value < low) return low;
    if (value > high) return high;
    return value;
}

}

Player::Player(const std::string& name)
    : points_(0), playerName_(cleanName(name)), raisedInRound_(-1) {}

// Display name cannot be empty. Max 16 characters.
std::string Player::cleanName(const std::string& name) {
    if (name.empty()) return "Player";
    return name.substr(0, kMaxNameLength);
}

void Player::startingBalance(int chips) {
    points_ = clampInt(chips, kMinStartingChips, kMaxStartingChips);
}

int Player::bet(int amount) {
    if (amount < 0) amount = 0;
    if (amount > points_) amount = points_; // all-in
    points_ -= amount;
    return amount;
}

int Player::payAnte(int ante) { return bet(ante); }

int Player::bettingRound(const StateGame& state) {
    const int cards = static_cast<int>(state.communityCards.size());
    if (cards >= 5) return 3; // river
    if (cards == 4) return 2; // turn
    if (cards >= 3) return 1; // flop
    return 0; // pre-flop
}

bool Player::hasRaisedThisRound(const StateGame& state) const {
    return raisedInRound_ == bettingRound(state);
}

void Player::startNewRound() { raisedInRound_ = -1; }

void Player::addPoints(int chips) { if (chips > 0) points_ += chips; }

bool Player::receiveCard(const Card& card) {
    if (static_cast<int>(hand_.size()) >= kHandSize) return false;
    hand_.push_back(card);
    return true;
}

void Player::clearHand() {
    hand_.clear();
    raisedInRound_ = -1; //can raise again pre-flop
}

bool Player::hasChips() const { return points_ > 0; }

int Player::getPoints() const { return points_; }
const std::string& Player::getName() const { return playerName_; }
const std::vector<Card>& Player::getHand() const { return hand_; }

std::string Player::getStatus() const {
    return playerName_ + " | Chips: " + std::to_string(points_);
}

bool Player::canCheck(const StateGame& state) const { return state.amountToCall == 0; }

// can only raise once per turn, but every player can raise.
// A new raise is allowed after every new card.
bool Player::canRaise(const StateGame& state) const {
    return !hasRaisedThisRound(state) && points_ > state.amountToCall;
}

int Player::minRaiseTotal(const StateGame& state) const {
    const int step = maxInt(state.minRaise, 1);
    return minInt(state.amountToCall + step, points_);
}

int Player::maxRaiseTotal() const { return points_; }

int Player::chooseRaiseAmount(const StateGame& state) {
    const int amount = clampInt(decideRaiseAmount(state),
                                  minRaiseTotal(state), maxRaiseTotal());
    raisedInRound_ = bettingRound(state);
    return amount;
}

namespace {

const char* kCategoryNames[] = {
    "High Card", "One Pair", "Two Pair", "Three of a Kind", "Straight",
    "Flush", "Full House", "Four of a Kind", "Straight Flush", "Royal Flush"
};

// If Card / Suit / CardRank change, only these two functions need updating.

// Rank as a number 2..14. Ace is always 14 here
// even if CardRank stores Ace as 1.
int rankOf(const Card& c) {
    const int r = static_cast<int>(c.getRank());
    return (r == 1) ? 14 : r;
}

// Suit as a number, so it can be compared and used as a map key.
int suitOf(const Card& c) { return static_cast<int>(c.getSuit()); }

constexpr int kRankSlots = 15; // index 0~14
constexpr int kSuitSlots = 4; // deck has 4 suits

struct CardCounts{
    int rankCount[kRankSlots] = {};
    bool hasRank[kRankSlots] = {};
    int suitValue[kSuitSlots] = {};
    int suitCount[kSuitSlots] = {};
    bool suitHasRank[kSuitSlots][kRankSlots] = {};
    int suitsUsed = 0;
};

int suitSlot(CardCounts& counts, int suit){
    for(int i = 0; i< counts.suitsUsed; ++i)
        if(counts.suitValue[i] == suit) return i;
    if(counts.suitsUsed < kSuitSlots){
        counts.suitValue[counts.suitsUsed] = suit;
        return counts.suitsUsed++;
    }
    return kSuitSlots -1;
}

CardCounts countCards(const std::vector<Card>& cards){
    CardCounts counts;
    for(const Card& c : cards){
        const int x = rankOf(c);
        if(x < 2|| x > 14) continue;
        const int slot = suitSlot(counts, suitOf(c));
        counts.rankCount[x]++;
        counts.hasRank[x] = true;
        counts.suitCount[slot]++;
        counts.suitHasRank[slot][x] = true;
    }
    return counts;
}
// Longest run of consecutive ranks
int longestRun(const bool present[kRankSlots]){
    bool ranks[kRankSlots];
    for(int j = 0; j< kRankSlots; ++j) ranks[j] = present[j];
    ranks[1] = present[14];

    int best = 0, int run = 0;
    for(int j=1;j<=14;++j){
        run = ranks[j]? run +1 : 0;
        best = maxInt(best, run);
    }
    return best;
}

bool isRoyal(const bool present[kRankSlots]) {
    for (int r = 10; r <= 14; ++r)
        if (!present[r]) return false;
    return true;
}

// Best category for any number of cards.
int categoryOf(const std::vector<Card>& cards) {
    if (cards.empty()) return 0;
    const CardCounts counts = countCards(cards);

    bool flush = false, straightFlush = false, royal = false;
    for (int i = 0; i< counts.suitsUsed; ++i) {
        if (counts.suitCount[i] >=5) {
            flush = true;
            if (longestRun(counts.suitHasRank[i]) >= 5) straightFlush = true;
            if (isRoyal(counts.suitHasRank[i])) royal = true;
        }
    }
    const bool straight = longestRun(counts.hasRank) >= 5;

    int fours = 0, threes = 0, pairs = 0;
    for (int r = 2; r<=14;++r) {
        if (counts.rankCount[r] == 4) fours++;
        else if (counts.rankCount[r] == 3) threes++;
        else if (counts.rankCount[r] == 2) pairs++;
    }

    if (royal) return 9;
    if (straightFlush) return 8;
    if (fours > 0) return 7;
    if (threes > 0 && (pairs > 0 || threes > 1)) return 6;
    if (flush) return 5;
    if (straight) return 4;
    if (threes > 0) return 3;
    if (pairs >= 2) return 2;
    if (pairs == 1) return 1;
    return 0;
}

// Pre-flop strength from the 2 hole cards
double preflopStrength(const Card& a, const Card& b) {
    const int hi = maxInt(rankOf(a), rankOf(b));
    const int lo = minInt(rankOf(a), rankOf(b));

    if (hi == lo) return 0.50 + (hi - 2) / 12.0 * 0.50; // 22 = 0.50 ... AA = 1.00

    double s = (hi - 2) / 12.0 * 0.45 + (lo - 2) / 12.0 * 0.20;
    if (suitOf(a) == suitOf(b)) s += 0.06;  // suited
    // Ace can also be 1, so A~5 are close together (wheel A-2-3-4-5).
    const int gap = (hi == 14 && lo <= 5) ? lo - 1 : hi - lo;
    if (gap == 1) s += 0.05; // connectors
    else if (gap == 2) s += 0.02;
    else if (gap >= 5) s -= 0.05; // far apart
    return clampDouble(s, 0.0, 1.0);
}

}

HandInfo Player::evaluateHand(const StateGame& state) const {
    HandInfo info;

    // Only the first 5 community cards exist in Texas Hold'em.
    std::vector<Card> board = state.communityCards;
    if (static_cast<int>(board.size()) > kMaxCommunity)
        board.erase(board.begin() + kMaxCommunity, board.end());

    std::vector<Card> all = hand_;
    all.insert(all.end(), board.begin(), board.end());

    info.category = categoryOf(all);
    info.name = kCategoryNames[info.category];

    // Pre-flop
    if (board.empty()) {
        if (hand_.size() == 2) {
            info.strength = preflopStrength(hand_[0], hand_[1]);
            if (rankOf(hand_[0]) == rankOf(hand_[1])) info.name = "Pocket Pair";
        }
        return info;
    }

    // Post-flop
    int highHole = 2;
    for (const Card& c : hand_) highHole = maxInt(highHole, rankOf(c));

    // If the board alone already makes this hand, everyone shares it.
    const bool boardMakesIt = categoryOf(board) >= info.category;

    if (info.category == 0 || boardMakesIt) {
        info.strength = 0.05 + (highHole - 2) / 12.0 * 0.15;
    } else if (info.category == 1) {
        const CardCounts counts = countCards(all);
        int pairRank = 2;
        for (int y =2; y<=14;++y) if (counts.rankCount[y] == 2) pairRank = y;
        info.strength = 0.25 + (pairRank - 2) / 12.0 * 0.20;
    } else {
        static const double kScore[] = {0, 0, 0.55, 0.68, 0.78, 0.83, 0.90, 0.96, 0.99, 1.00};
        info.strength = kScore[info.category];
    }

    // Draws only matter while cards are still to come
    if (static_cast<int>(board.size()) < kMaxCommunity && info.category < 4) {
        const CardCounts counts = countCards(all);
        for(int h = 0; h < counts.suitsUsed; ++h)
            if(counts.suitCount[h] ==4)info.flushDraw = true;
        info.straightDraw = longestRun(counts.hasRank) == 4;
    }
    return info;
}