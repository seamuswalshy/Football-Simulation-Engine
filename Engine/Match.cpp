#include "Engine/Match.h"
#include <iostream>
#include <algorithm>
#include "Simulation/Decision.h"
#include "Simulation/Probability.h"
#include <cmath>
#include <thread>
#include <chrono>

void Match::wait(int ms) const {
    if (realtime && ms > 0)
        std::this_thread::sleep_for(std::chrono::milliseconds(ms));
}

void Match::say(int minute, const std::string& text) const {
    std::cout << "  " << minute << "'  " << text << "\n";
    std::cout.flush();
}

Team& Match::team(Side s) {
    return (s == Side::Home) ? home : away;
}

const Team& Match::team(Side s) const {
    return (s == Side::Home) ? home : away;
}

void Match::clampToPitch(Vec2& p) const {
    p.x = std::clamp(p.x, 0.0, pitchLength);
    p.y = std::clamp(p.y, 0.0, pitchWidth);
}

void Match::updateBallFlags() {
    for (auto& pl : home.players) pl.hasBall = false;
    for (auto& pl : away.players) pl.hasBall = false;

    Team& t = team(possession.side);
    if (!t.players.empty()) {
        int idx = std::clamp(possession.playerIndex, 0, static_cast<int>(t.players.size()) - 1);
        possession.playerIndex = idx;
        t.players[idx].hasBall = true;
        ballPos = t.players[idx].pos;
    }
}

void Match::setKickoff(Side s, int playerIndex) {
    possession.side = s;
    possession.playerIndex = playerIndex;
    updateBallFlags();
}

static double dist2(const Vec2& a, const Vec2& b) {
    const double dx = a.x - b.x;
    const double dy = a.y - b.y;
    return dx * dx + dy * dy;
}

static double dist(const Vec2& a, const Vec2& b) {
    return std::sqrt(dist2(a, b));
}

double Match::distanceToOpponentGoal(const Player& p) const {
    const bool homeHasBall = (possession.side == Side::Home);
    const Vec2 goal = { homeHasBall ? pitchLength : 0.0, pitchWidth / 2.0 };
    return dist(p.pos, goal);
}

bool Match::isInFinalThird(const Player& p) const {
    const bool homeHasBall = (possession.side == Side::Home);
    if (homeHasBall)
        return p.pos.x > pitchLength * 0.66;
    else
        return p.pos.x < pitchLength * 0.33;
}

int Match::countCrowders(const Player& ballCarrier, double radiusMeters) const {
    const double r2 = radiusMeters * radiusMeters;
    const Team& opp = (possession.side == Side::Home) ? away : home;
    int count = 0;
    for (const auto& d : opp.players) {
        if (dist2(d.pos, ballCarrier.pos) <= r2) count++;
    }
    return count;
}

double Match::computePressure01(const Player& ballCarrier) const {
    const Team& opp = (possession.side == Side::Home) ? away : home;

    double nearest = 1e9;
    double bestDefSkill = 0.0;
    for (const auto& d : opp.players) {
        double dd = dist(d.pos, ballCarrier.pos);
        if (dd < nearest) {
            nearest = dd;
            bestDefSkill = d.defending / 100.0;
        }
    }

    auto clamp01 = [](double v) { return std::clamp(v, 0.0, 1.0); };
    double nearestComponent = 1.0 - clamp01((nearest - 1.0) / (6.0 - 1.0));

    int in2m = countCrowders(ballCarrier, 2.0);
    int in4m = countCrowders(ballCarrier, 4.0);
    double crowdComponent = clamp01((in2m * 0.7 + in4m * 0.3) / 3.0);

    double qualityBoost = 0.7 + 0.3 * bestDefSkill;
    double pressure01 = 0.60 * nearestComponent * qualityBoost + 0.40 * crowdComponent;
    return clamp01(pressure01);
}

void Match::initialisePositions() {
    auto place = [&](Team& t, bool isHome) {
        const double midY = pitchWidth / 2.0;
        const double gkX = isHome ? 2.0 : (pitchLength - 2.0);
        const double defX = isHome ? pitchLength * 0.28 : pitchLength * 0.72;
        const double atkX = isHome ? pitchLength * 0.62 : pitchLength * 0.38;

        const Vec2 slots[5] = {
            { gkX,  midY },
            { defX, midY - 6.0 },
            { defX, midY + 6.0 },
            { atkX, midY - 5.0 },
            { atkX, midY + 5.0 }
        };

        for (size_t i = 0; i < t.players.size(); ++i) {
            Vec2 p = slots[std::min<size_t>(i, 4)];
            clampToPitch(p);
            t.players[i].pos = p;
            t.players[i].hasBall = false;
        }
        };

    place(home, true);
    place(away, false);
    ballPos = { pitchLength / 2.0, pitchWidth / 2.0 };
}

void Match::movePlayersOneMinute(int minute) {
    movePlayersTactically(minute);
}

void Match::movePlayersTactically(int ) {
    const bool homeHasBall = (possession.side == Side::Home);
    Team& atkTeam = homeHasBall ? home : away;
    Team& defTeam = homeHasBall ? away : home;

    const double defGoalX = homeHasBall ? 0.0 : pitchLength;
    const double atkDir = homeHasBall ? 1.0 : -1.0;
    const double midY = pitchWidth / 2.0;

    Player& carrier = atkTeam.players[
        std::clamp(possession.playerIndex, 0, static_cast<int>(atkTeam.players.size()) - 1)];
    carrier.pos.x += atkDir * 0.8;
    clampToPitch(carrier.pos);
    ballPos = carrier.pos;

    for (int i = 0; i < static_cast<int>(atkTeam.players.size()); ++i) {
        if (i == possession.playerIndex) continue;
        Player& p = atkTeam.players[i];

        bool isDefensiveAnchor = (p.defending >= 75);

        if (isDefensiveAnchor) {
            double targetX = defGoalX + atkDir * pitchLength * 0.30;
            double dx = (targetX - p.pos.x) * 0.15;
            double dy = (midY - p.pos.y) * 0.08;
            p.pos.x += dx + (rng.next() - 0.5) * 0.3;
            p.pos.y += dy + (rng.next() - 0.5) * 0.5;
        }
        else {
            double targetX = carrier.pos.x + atkDir * 5.0;
            double spreadY = (i % 2 == 0) ? midY - 8.0 : midY + 8.0;
            double dx = (targetX - p.pos.x) * 0.12;
            double dy = (spreadY - p.pos.y) * 0.10;
            p.pos.x += dx + (rng.next() - 0.5) * 0.4;
            p.pos.y += dy + (rng.next() - 0.5) * 0.6;
        }
        clampToPitch(p.pos);
    }

    for (int i = 0; i < static_cast<int>(defTeam.players.size()); ++i) {
        Player& p = defTeam.players[i];
        bool isPresser = (p.defending >= 70);

        if (isPresser) {
            double dx = (carrier.pos.x - p.pos.x) * 0.12;
            double dy = (carrier.pos.y - p.pos.y) * 0.10;
            p.pos.x += dx + (rng.next() - 0.5) * 0.3;
            p.pos.y += dy + (rng.next() - 0.5) * 0.3;
        }
        else {
            double shieldX = defGoalX + (carrier.pos.x - defGoalX) * 0.30;
            double dx = (shieldX - p.pos.x) * 0.10;
            double dy = (midY - p.pos.y) * 0.06;
            p.pos.x += dx + (rng.next() - 0.5) * 0.3;
            p.pos.y += dy + (rng.next() - 0.5) * 0.5;
        }
        clampToPitch(p.pos);
    }
}

const Player& Match::ballCarrier() const {
    const Team& t = team(possession.side);
    return t.players[std::clamp(possession.playerIndex, 0, static_cast<int>(t.players.size()) - 1)];
}

Player& Match::ballCarrier() {
    Team& t = team(possession.side);
    return t.players[std::clamp(possession.playerIndex, 0, static_cast<int>(t.players.size()) - 1)];
}

int Match::pickPassTarget() const {
    const Team& t = team(possession.side);
    if (t.players.size() <= 1) return 0;

    const bool homeHasBall = (possession.side == Side::Home);
    const Vec2 goal = { homeHasBall ? pitchLength : 0.0, pitchWidth / 2.0 };

    double bestD = 1e9;
    int bestIdx = 0;
    for (int i = 0; i < static_cast<int>(t.players.size()); ++i) {
        if (i == possession.playerIndex) continue;
        double d = dist(t.players[i].pos, goal);
        if (d < bestD) { bestD = d; bestIdx = i; }
    }
    return bestIdx;
}

Match::NearestDefender Match::nearestDefenderTo(const Vec2& target) const {
    const Team& opp = (possession.side == Side::Home) ? away : home;
    double bestD = 1e9;
    int bestStat = 50;
    for (const auto& d : opp.players) {
        double dd = dist(d.pos, target);
        if (dd < bestD) {
            bestD = dd;
            bestStat = d.defending;
        }
    }
    return { bestStat, bestD };
}

int Match::nearestDefenderStat(const Player& bc) const {
    const Team& opp = (possession.side == Side::Home) ? away : home;
    double bestD = 1e9;
    int bestStat = 50;
    for (const auto& d : opp.players) {
        double dd = dist(d.pos, bc.pos);
        if (dd < bestD) {
            bestD = dd;
            bestStat = d.defending;
        }
    }
    return bestStat;
}

void Match::turnover(int minute) {
    possession.side = (possession.side == Side::Home) ? Side::Away : Side::Home;
    Team& t = team(possession.side);
    if (!t.players.empty()) {
        double bestProb = -1.0;
        int bestIdx = 0;
        for (int i = 0; i < static_cast<int>(t.players.size()); ++i) {
            double d = dist(t.players[i].pos, ballPos);
            double tp = tackleProbability(t.players[i].defending, d);
            if (tp > bestProb) { bestProb = tp; bestIdx = i; }
        }
        possession.playerIndex = bestIdx;
    }
    updateBallFlags();
}

void Match::resolveShot(int minute) {
    const Player& shooter = ballCarrier();
    double d = distanceToOpponentGoal(shooter);
    double prob = shotProbability(shooter, d);

    say(minute, commentary.shotAttempt(shooter.name, static_cast<int>(d)));
    wait(1200);

    if (rng.chance(prob)) {
        team(possession.side).goals++;

        std::string scorerName = shooter.name;
        std::string teamName = team(possession.side).name;

        Side scoringSide = possession.side;
        Side conceding = (scoringSide == Side::Home) ? Side::Away : Side::Home;

        std::cout << "\n";
        say(minute, commentary.goal(scorerName, teamName,
            home.goals, away.goals, home.name, away.name));
        std::cout << "\n";
        wait(3000);

        initialisePositions();
        setKickoff(conceding, 0);
    }
    else {
        if (rng.chance(0.5))
            say(minute, commentary.shotSaved(shooter.name));
        else
            say(minute, commentary.shotMissed(shooter.name));

        wait(600);
        turnover(minute);
    }
}

void Match::resolvePass(int minute) {
    Player& passer = ballCarrier();
    int targetIdx = pickPassTarget();
    const Team& t = team(possession.side);
    const Vec2& receiverPos = t.players[targetIdx].pos;
    double passDistance = dist(passer.pos, receiverPos);
    double pressure01 = computePressure01(passer);

    NearestDefender nd = nearestDefenderTo(receiverPos);
    double prob = passProbability(passer, passDistance, pressure01,
        nd.stat, nd.distance);

    if (rng.chance(prob)) {
        possession.playerIndex = targetIdx;
        updateBallFlags();
        say(minute, commentary.passComplete(passer.name, t.players[targetIdx].name));
    }
    else {
        const Team& opp = (possession.side == Side::Home) ? away : home;
        std::string interceptorName = opp.players.empty() ? "defender" : opp.players[0].name;
        double bestD = 1e9;
        for (const auto& op : opp.players) {
            double dd = dist(op.pos, receiverPos);
            if (dd < bestD) { bestD = dd; interceptorName = op.name; }
        }

        say(minute, commentary.passIntercepted(passer.name, interceptorName));
        wait(500);
        turnover(minute);
    }
}

void Match::resolveDribble(int minute) {
    Player& dribbler = ballCarrier();
    double pressure01 = computePressure01(dribbler);
    int defStat = nearestDefenderStat(dribbler);
    double prob = dribbleProbability(dribbler, pressure01, defStat);

    if (rng.chance(prob)) {
        const bool homeHasBall = (possession.side == Side::Home);
        double dir = homeHasBall ? 1.0 : -1.0;
        dribbler.pos.x += dir * 3.0;
        dribbler.pos.y += (rng.next() - 0.5) * 2.0;
        clampToPitch(dribbler.pos);
        ballPos = dribbler.pos;

        say(minute, commentary.dribbleSuccess(dribbler.name));
    }
    else {
        const Team& opp = (possession.side == Side::Home) ? away : home;
        std::string tacklerName = "defender";
        double bestD = 1e9;
        for (const auto& op : opp.players) {
            double dd = dist(op.pos, dribbler.pos);
            if (dd < bestD) { bestD = dd; tacklerName = op.name; }
        }

        say(minute, commentary.dribbleTackled(dribbler.name, tacklerName));
        wait(500);
        turnover(minute);
    }
}

void Match::drainStamina() {
    for (auto& p : home.players)
        p.stamina = std::max(0.1, p.stamina - 0.003);
    for (auto& p : away.players)
        p.stamina = std::max(0.1, p.stamina - 0.003);

    Player& carrier = ballCarrier();
    carrier.stamina = std::max(0.1, carrier.stamina - 0.004);
}

void Match::simulate() {
    initialisePositions();
    setKickoff(Side::Home, 0);

    std::cout << "\n";
    std::cout << "  +-----------------------------------------+\n";
    std::cout << "  |          " << home.name;
    for (int i = static_cast<int>(home.name.size()); i < 10; i++) std::cout << ' ';
    std::cout << " vs ";
    std::cout << away.name;
    for (int i = static_cast<int>(away.name.size()); i < 10; i++) std::cout << ' ';
    std::cout << "  |\n";
    std::cout << "  +-----------------------------------------+\n\n";

    wait(1500);

    std::cout << "  " << commentary.kickoff(home.name, away.name) << "\n\n";
    wait(1500);

    for (int minute = 1; minute <= 90; minute++) {

        if (minute == 46) {
            std::cout << "\n  -----------------------------------------\n";
            std::cout << "  " << commentary.halftime(home.name, home.goals,
                away.name, away.goals) << "\n";
            std::cout << "  -----------------------------------------\n\n";
            wait(3000);
            std::cout << "  " << commentary.secondHalf() << "\n\n";
            wait(1000);
        }

        movePlayersOneMinute(minute);

        drainStamina();

        if (rng.chance(0.04)) {
            turnover(minute);
            say(minute, commentary.looseballWon(
                ballCarrier().name, team(possession.side).name));
            wait(delayMs);
            continue;
        }

        const Player& carrier = ballCarrier();
        double d = distanceToOpponentGoal(carrier);
        double pressure01 = computePressure01(carrier);
        Action action = chooseAction(carrier, d, pressure01, minute);

        if (rng.chance(0.30)) {
            if (pressure01 > 0.65) {
                const Team& opp = (possession.side == Side::Home) ? away : home;
                say(minute, commentary.underPressure(carrier.name, opp.name));
                wait(delayMs / 2);
            }
            else if (isInFinalThird(carrier)) {
                say(minute, commentary.attacking(
                    team(possession.side).name, carrier.name));
                wait(delayMs / 2);
            }
            else {
                say(minute, commentary.possession(
                    team(possession.side).name, carrier.name));
                wait(delayMs / 2);
            }
        }

        switch (action) {
        case Action::Shoot:   resolveShot(minute);    break;
        case Action::Pass:    resolvePass(minute);    break;
        case Action::Dribble: resolveDribble(minute); break;
        }

        int pauseMs = delayMs;
        if (action == Action::Shoot) pauseMs = delayMs * 2;
        else if (rng.chance(0.15))   pauseMs = delayMs / 3;
        wait(pauseMs);
    }

    std::cout << "\n  =========================================\n";
    std::cout << "  " << commentary.fulltime(home.name, home.goals,
        away.name, away.goals) << "\n";
    std::cout << "\n";
    std::cout << "  +-----------------------------------------+\n";
    std::cout << "  |             FULL TIME                    |\n";
    std::cout << "  |          ";
    std::cout << home.name;
    for (int i = static_cast<int>(home.name.size()); i < 10; i++) std::cout << ' ';
    std::cout << " " << home.goals << " - " << away.goals << " ";
    std::cout << away.name;
    for (int i = static_cast<int>(away.name.size()); i < 10; i++) std::cout << ' ';
    std::cout << "  |\n";
    std::cout << "  +-----------------------------------------+\n\n";
}