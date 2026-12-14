//Kacper Surowiak
#include "CardScore.h"
#include "Player.h"

namespace {
const char* kNames[] = {
    "High Card", "One Pair", "Two Pair", "Three of a Kind", "Straight",
    "Flush", "Full House", "Four of a Kind", "Straight Flush", "Royal Flush"
};
}

// Ace is stored as 1 in Rank, but in poker it is the highest card.
int CardScore::rankValue(const Card& card) {
    const int r = static_cast<int>(card.getRank());
    return (r == 1) ? 14 : r;
}

int CardScore::suitIndex(const Card& card) {
    const int s = static_cast<int>(card.getSuit());
    return (s >= 0 && s < 4) ? s : 0;
}

// present[r] is true if rank r is in the hand. Ace also counts as 1 (A-2-3-4-5).
int CardScore::straightHigh(const bool present[15]) {
    bool ranks[15];
    for (int r = 0; r < 15; ++r) ranks[r] = present[r];
    ranks[1] = present[14];

    for (int high = 14; high >= 5; --high) {
        bool fiveInARow = true;
        for (int r = high; r > high - 5; --r) {
            if (!ranks[r]) { fiveInARow = false; break; }
        }
        if (fiveInARow) return high;
    }
    return 0;
}

CardScore::CardScore(const std::vector<Card>& hand, const std::vector<Card>& river) {
    std::vector<Card> cards = hand;
    for (const Card& c : river) cards.push_back(c);

    // Count ranks and suits
    int rankCount[15] = {};
    int suitCount[4] = {};
    bool present[15] = {};
    bool suitHasRank[4][15] = {};
    for (const Card& c : cards) {
        const int r = rankValue(c);
        const int s = suitIndex(c);
        rankCount[r]++;
        suitCount[s]++;
        present[r] = true;
        suitHasRank[s][r] = true;
    }

    // Straight flush / royal flush
    for (int s = 0; s < 4; ++s) {
        if (suitCount[s] < 5) continue;
        const int high = straightHigh(suitHasRank[s]);
        if (high == 14) { score_ = {RoyalFlush}; return; }
        if (high > 0)   { score_ = {StraightFlush, high}; return; }
    }

    // Find quads, trips and pairs, highest rank first
    int quad = 0;
    std::vector<int> trips, pairs, singles;
    for (int r = 14; r >= 2; --r) {
        if (rankCount[r] == 4) quad = r;
        else if (rankCount[r] == 3) trips.push_back(r);
        else if (rankCount[r] == 2) pairs.push_back(r);
        else if (rankCount[r] == 1) singles.push_back(r);
    }

    // Four of a kind: + the best other card
    if (quad > 0) {
        int kicker = 0;
        for (int r = 14; r >= 2; --r) {
            if (r != quad && rankCount[r] > 0) { kicker = r; break; }
        }
        score_ = {FourOfAKind, quad, kicker};
        return;
    }

    // Full house: best trips + best pair (a second trips also counts as the pair)
    if (!trips.empty() && (trips.size() >= 2 || !pairs.empty())) {
        int pairRank = pairs.empty() ? 0 : pairs[0];
        if (trips.size() >= 2 && trips[1] > pairRank) pairRank = trips[1];
        score_ = {FullHouse, trips[0], pairRank};
        return;
    }

    // Flush: the 5 highest cards of that suit
    for (int s = 0; s < 4; ++s) {
        if (suitCount[s] < 5) continue;
        score_ = {Flush};
        for (int r = 14; r >= 2 && score_.size() < 6; --r)
            if (suitHasRank[s][r]) score_.push_back(r);
        return;
    }

    // Straight
    const int high = straightHigh(present);
    if (high > 0) { score_ = {Straight, high}; return; }

    // Three of a kind: + 2 best other cards
    if (!trips.empty()) {
        score_ = {ThreeOfAKind, trips[0]};
        for (int r = 14; r >= 2 && score_.size() < 4; --r)
            if (r != trips[0] && rankCount[r] > 0) score_.push_back(r);
        return;
    }

    // Two pair: higher pair, lower pair + best other card
    if (pairs.size() >= 2) {
        score_ = {TwoPair, pairs[0], pairs[1]};
        for (int r = 14; r >= 2; --r) {
            if (r != pairs[0] && r != pairs[1] && rankCount[r] > 0) { score_.push_back(r); break; }
        }
        return;
    }

    // One pair: + 3 best other cards
    if (pairs.size() == 1) {
        score_ = {OnePair, pairs[0]};
        for (int r = 14; r >= 2 && score_.size() < 5; --r)
            if (r != pairs[0] && rankCount[r] > 0) score_.push_back(r);
        return;
    }

    // High card: the 5 best cards
    score_ = {HighCard};
    for (int r = 14; r >= 2 && score_.size() < 6; --r)
        if (rankCount[r] > 0) score_.push_back(r);
}

const std::vector<int>& CardScore::getCardScore() const { return score_; }
int CardScore::getCategory() const { return score_.empty() ? 0 : score_[0]; }
std::string CardScore::getName() const { return kNames[getCategory()]; }

bool CardScore::operator>(const CardScore& other) const { return score_ > other.score_; }
bool CardScore::operator<(const CardScore& other) const { return score_ < other.score_; }
bool CardScore::operator==(const CardScore& other) const { return score_ == other.score_; }

std::vector<Player*> CardScore::findWinners(const std::vector<Player*>& players,
                                            const std::vector<Card>& river) {
    std::vector<Player*> winners;
    std::vector<int> best;
    for (Player* p : players) {
        if (p == nullptr) continue;
        const CardScore score(p->getHand(), river);
        if (winners.empty() || score.getCardScore() > best) {
            winners.clear();
            winners.push_back(p);
            best = score.getCardScore();
        } else if (score.getCardScore() == best) {
            winners.push_back(p);   // tie: split pot
        }
    }
    return winners;
}
