// BotPlayer.cpp - implementation for the BotPlayer class.
/*CSCE 306: OOP Software Development
*  Group 4
*  Professor: Dr.Kim
*  Contributors: Ryoto Murachi
*  Start Date: 10/13/2026
*  CurDate: 12/04/2026
*/
#include "BotPlayer.h"

namespace{
int maxInt(int a, int b) { return (a > b) ? a : b; }

int clampInt(int value, int low, int high) {
    if (value < low) return low;
    if (value > high) return high;
    return value;
}
}

namespace {
constexpr double kAnyPrice = 1e9; // bluff no matter how expensive
constexpr double kFlushDrawEq = 0.25; // extra value of a flush draw
constexpr double kStraightDrawEq = 0.20; // extra value of a straight draw
constexpr double kPressureBonus = 0.35; // max extra bluff chance from stack pressure
constexpr double kCommittedRatio = 0.5; // stack < pot * this -> opponent will not fold
constexpr double kMaxPressureRatio = 3.0; // stack > pot * this -> shoving risks too much
}

// ----------------------------------------------------------------------------
// Difficulty table - change these numbers to tune the bots.
//
//  1 Beginner : very random, calls almost everything, bluffs constantly.
//  2 Easy : calls too much, bluffs often without thinking about price.
//  3 Normal : folds weak hands, bluffs a little, notices short stacks a bit.
//  4 Hard : pot odds, draws, semi-bluffs, uses stack pressure well.
//  5 Expert : almost no mistakes, slow-plays monsters, full stack pressure.
// ----------------------------------------------------------------------------
const BotPlayer::Profile& BotPlayer::profileFor(Difficulty difficulty) {
    
    static const Profile kBeginner{"Beginner", 0.25, false, 0.10, 0.00, 0.85, 0.35, kAnyPrice, true,  false, 0.00, 0.00, 0.0, 0.50};
    static const Profile kEasy    {"Easy",     0.15, false, 0.15, 0.00, 0.80, 0.25, kAnyPrice, true,  false, 0.00, 0.00, 0.0, 0.75};
    static const Profile kNormal  {"Normal",   0.08, false, 0.30, 0.00, 0.65, 0.12, 0.50,      true,  false, 0.00, 0.00, 0.3, 1.00};
    static const Profile kHard    {"Hard",     0.03, true,  0.00, 0.05, 0.60, 0.10, 0.34,     false,   true, 0.35, 0.00, 0.7, 1.50};
    static const Profile kExpert  {"Expert",   0.00, true,  0.00, 0.02, 0.58, 0.14, 0.34,     false,   true, 0.45, 0.25, 1.0, 2.00};

    switch (difficulty) {
        case Difficulty::Beginner: return kBeginner;
        case Difficulty::Easy: return kEasy;
        case Difficulty::Hard: return kHard;
        case Difficulty::Expert: return kExpert;
        default: return kNormal;
    }
}

BotPlayer::BotPlayer(const std::string& name, Difficulty difficulty)
    : Player(name), difficulty_(difficulty), lastRaise_(RaiseKind::None),
      lastWasBluff_(false), rng_(std::random_device{}()) {}

BotPlayer::BotPlayer(const std::string& name, int aiDifficulty)
    : BotPlayer(name, fromInt(aiDifficulty)) {}

Difficulty BotPlayer::fromInt(int value) {
    return static_cast<Difficulty>(clampInt(value, 1, 5));
}

void BotPlayer::setDifficulty(Difficulty difficulty) { difficulty_ = difficulty; }
Difficulty BotPlayer::getDifficulty() const { return difficulty_; }
std::string BotPlayer::getDifficultyName() const { return profileFor(difficulty_).name; }
// Harder bots start with more chips.
void BotPlayer::startingBalance(int baseChips) {
    const double scaled = baseChips * profileFor(difficulty_).chipMultiplier;
    Player::startingBalance(roundToChips(static_cast<int>(scaled)));
}

std::string BotPlayer::getStatus() const {
    return getName() + " [" + getDifficultyName() + "] | Chips: " + std::to_string(getPoints());
}

bool BotPlayer::wasBluffing() const { return lastWasBluff_; }
bool BotPlayer::wasPressureBluff() const { return lastWasBluff_ && lastRaise_ == RaiseKind::Pressure; }

double BotPlayer::random01() {
    std::uniform_real_distribution<double> dist(0.0, 1.0);
    return dist(rng_);
}

Action BotPlayer::bluff(const HandInfo& info, bool pressure) {
    // Only a genuinely weak hand counts as a bluff. A weak bot that misreads
    // a strong hand and raises is not bluffing
    lastWasBluff_ = info.strength < 0.35;
    lastRaise_ = pressure ? RaiseKind::Pressure : RaiseKind::Bluff;
    return Action::Raise;
}

// Stack pressure: a big raise scares opponents who would have to risk most
// or all of their remaining chips to call. The harder the bot, the more it notices this.
double BotPlayer::stackPressure(const StateGame& state, const Profile& p) const {
    if (p.pressureSkill <= 0.0 || state.opponentChips.empty()) return 0.0;

    const int myChips = getPoints() - state.amountToCall; // chips left after calling
    int scared = 0;
    for (int opp : state.opponentChips) {
        if (opp <= 0) continue; // already all-in
        const bool weCover = myChips >= opp;
        const bool tooDeep = opp > state.pot * kMaxPressureRatio;
        const bool committed = opp < state.pot * kCommittedRatio;
        if (tooDeep) continue;
        // Weaker bots don't notice that committed players won't fold.
        const bool countsAsScared = weCover && (!committed || p.pressureSkill < 0.5);
        if (countsAsScared) scared++;
    }

    const int opponents = static_cast<int>(state.opponentChips.size());
    const double fractionScared = static_cast<double>(scared) / opponents;
    const double multiway = 1.0 / opponents; // harder vs. many players
    return fractionScared * multiway * p.pressureSkill;
}

// One decision routine for every level; the Profile decides the style.
Action BotPlayer::chooseAction(const StateGame& state) {
    lastWasBluff_ = false;
    lastRaise_ = RaiseKind::None;

    const Profile& p = profileFor(difficulty_);
    const HandInfo info = evaluateHand(state);

    const bool preflop = state.communityCards.empty();
    const bool check   = canCheck(state);
    const bool raise   = canRaise(state);
    const bool hasDraw = p.countsDraws && (info.flushDraw || info.straightDraw);
    const int  toCall  = state.amountToCall;

    // Strength as this bot sees it
    double s = info.strength + (random01() * 2.0 - 1.0) * p.noise;
    if (p.countsDraws && info.flushDraw) s += kFlushDrawEq;
    if (p.countsDraws && info.straightDraw) s += kStraightDrawEq;

    // 1) Strong hand -> raise for value
    const double madeStrength = p.usePotOdds ? info.strength : s;
    if (madeStrength >= p.raiseMin && raise) {
        if (check && random01() < p.trapRate) return Action::Check;
        lastRaise_ = RaiseKind::Value;
        return Action::Raise;
    }

    // 2) Drawing hand -> semi-bluff.
    if (hasDraw && raise && random01() < p.semiBluffRate) return bluff(info, false);

    // 3) Stack-pressure bluff: raise big with nothing to make short stacks fold.
    const double pressure = (raise && (p.bluffPreflop || !preflop))
                          ? stackPressure(state, p) : 0.0;
    if (pressure > 0.0 && random01() < pressure * kPressureBonus) return bluff(info, true);

    // Is a normal bluff allowed right now?
    const bool bluffOk = raise
                      && (p.bluffPreflop || !preflop)
                      && toCall <= state.pot * p.bluffMaxCall;

    // 4) Nobody has bet -> check, or bluff.
    if (check) {
        if (bluffOk && random01() < p.bluffRate) return bluff(info, false);
        return Action::Check;
    }

    // 5) Facing a bet -> call if the hand is good enough.
    bool worthCalling;
    if (p.usePotOdds) {
        const double potOdds = static_cast<double>(toCall) / (state.pot + toCall);
        worthCalling = s >= potOdds + p.potOddsMargin;
    } else {
        worthCalling = s >= p.callMin;
    }
    if (worthCalling) return Action::Call;
    // 6) Weak hand -> bluff sometimes, otherwise fold.
    if (bluffOk && random01() < p.bluffRate) return bluff(info, false);
    return Action::Fold;
}

// bets in increments similar to chips.
// Small bets in red chips (5), bigger bets in green chips (25).
int BotPlayer::roundToChips(int amount) {
    const int step = (amount >= 100) ? 25 : 5;
    return (amount + step / 2) / step * step;
}

// Player::chooseRaiseAmount() clamps the result to the legal range.
int BotPlayer::decideRaiseAmount(const StateGame& state) {
    const int toCall = state.amountToCall;

    int amount = minRaiseTotal(state);
    switch (lastRaise_) {
        case RaiseKind::Pressure: {
            // Raise enough to put the biggest stack we cover all-in.
            const int myChipsAfterCall = getPoints() - toCall;
            int target = 0;
            for (int opp : state.opponentChips)
                if (opp <= myChipsAfterCall) target = maxInt(target, opp);
            amount = toCall + maxInt(target, state.pot);
            break;
        }
        case RaiseKind::Value:
            amount = toCall + state.pot * 3 / 4;
            break;
        case RaiseKind::Bluff:
            amount = toCall + state.pot / 2; // cheap 1/2 pot bluff
            break;
        case RaiseKind::None:
            break;
    }

    // Beginner / Easy pick sizes more randomly.
    if (difficulty_ == Difficulty::Beginner || difficulty_ == Difficulty::Easy) {
        amount = static_cast<int>(amount * (0.5 + random01()));
    }

    // All in means everything else uses chip steps.
    if (amount >= maxRaiseTotal()) return maxRaiseTotal();
    return maxInt(roundToChips(amount), minRaiseTotal(state));
}