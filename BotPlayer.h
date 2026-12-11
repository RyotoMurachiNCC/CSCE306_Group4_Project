// BotPlayer.h -bot player controlled player.
/*CSCE 306: OOP Software Development
*  Group 4
*  Professor: Dr.Kim
*  Contributors: Ryoto Murachi
*  Start Date: 10/13/2026
*  CurDate: 11/28/2026
*/
#pragma once
#include <random>
#include <string>
#include "Player.h"

enum class Difficulty { Beginner = 1, Easy = 2, Normal = 3, Hard = 4, Expert = 5 };

class BotPlayer : public Player {
public:
    BotPlayer(const std::string& name, Difficulty difficulty = Difficulty::Normal);
    BotPlayer(const std::string& name, int aiDifficulty); // from Settings (1..5)

    Action chooseAction(const StateGame& state) override; // never returns Quit

    // Starting chips depend on difficulty.
    void startingBalance(int baseChips) override;

    // "Bot1 [Hard] | Chips: 1500"
    std::string getStatus() const override;

    void setDifficulty(Difficulty difficulty);
    Difficulty getDifficulty() const;
    std::string getDifficultyName() const;

    bool wasBluffing() const; // last Raise was made with a weak hand
    bool wasPressureBluff() const; // ...and was a big raise to scare short stacks

protected:
    int decideRaiseAmount(const StateGame& state) override;

private:
    // Round to poker-chip steps (charter chips: 1, 5, 10, 25, 100).
    static int roundToChips(int amount);

    // How a difficulty level plays. One row per level in BotPlayer.cpp.
    struct Profile {
        const char* name;
        double noise; // random error added to hand strength
        bool   usePotOdds; // compare strength with the price of calling
        double callMin; // minimum strength to call
        double potOddsMargin; // extra strength needed to call
        double raiseMin; // strength needed to raise for value
        double bluffRate; // chance to bluff with a weak hand
        double bluffMaxCall; // bluff only if toCall <= pot * this
        bool   bluffPreflop; // allowed to bluff before the flop
        bool   countsDraws; // understands flush / straight draws
        double semiBluffRate; // chance to raise with a draw
        double trapRate; // chance to slow-play a strong hand //check
        double pressureSkill; // 0 = ignores stacks, 1 = uses stack pressure fully
        double chipMultiplier;// starting chips = base chips * this
    };

    // How much a big raise would scare the opponents (0.0 .. 1.0).
    double stackPressure(const StateGame& state, const Profile& p) const;

    static const Profile& profileFor(Difficulty difficulty);
    static Difficulty fromInt(int value);

    Action bluff(const HandInfo& info, bool pressure);
    double random01();

    enum class RaiseKind { None, Value, Bluff, Pressure };

    Difficulty difficulty_;
    RaiseKind lastRaise_;
    bool lastWasBluff_;
    std::mt19937 rng_;
};