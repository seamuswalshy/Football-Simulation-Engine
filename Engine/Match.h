#pragma once
#include "Model/Team.h"
#include "Engine/Random.h"
#include "Simulation/Commentary.h"

class Match {
private:
    Team home;
    Team away;
    Random rng;
    Commentary commentary;

    bool realtime = true;     
    int delayMs = 800;       

    static constexpr double pitchLength = 36.5;
    static constexpr double pitchWidth = 27.5;

    enum class Side { Home, Away };

    struct Possession {
        Side side = Side::Home;
        int playerIndex = 0;
    } possession;

    Vec2 ballPos{};

    Team& team(Side s);
    const Team& team(Side s) const;

    void initialisePositions();
    void setKickoff(Side s, int playerIndex);
    void updateBallFlags();

    void clampToPitch(Vec2& p) const;
    void movePlayersOneMinute(int minute);

    double distanceToOpponentGoal(const Player& p) const;
    double computePressure01(const Player& ballCarrier) const;
    int countCrowders(const Player& ballCarrier, double radiusMeters) const;

    bool isInFinalThird(const Player& p) const;

    void resolveShot(int minute);
    void resolvePass(int minute);
    void resolveDribble(int minute);
    void drainStamina();
    int pickPassTarget() const;
    void turnover(int minute);

    struct NearestDefender { int stat; double distance; };
    NearestDefender nearestDefenderTo(const Vec2& target) const;
    int nearestDefenderStat(const Player& ballCarrier) const;

    void movePlayersTactically(int minute);

    void wait(int ms) const;
    void say(int minute, const std::string& text) const;

public:
    Match(Team h, Team a)
        : home(h), away(a), commentary(rng) {
    }

    //constructor to disable real-time delays (for tests)
    Match(Team h, Team a, bool enableRealtime)
        : home(h), away(a), commentary(rng), realtime(enableRealtime) {
    }

    void simulate();

    const Player& ballCarrier() const;
    Player& ballCarrier();
    Vec2 getBallPosition() const { return ballPos; }  //for future pitch renderer
};