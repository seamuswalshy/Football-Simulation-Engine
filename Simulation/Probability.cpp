#include "Simulation/Probability.h"
#include "Model/Player.h"
#include <algorithm>

double shotProbability(const Player& p, double distance) {
    double base = p.shooting / 100.0;

    double distanceFactor = std::clamp(1.0 - (distance / 40.0), 0.0, 1.0);

    double staminaFactor = 0.6 + 0.4 * p.stamina;

    return std::clamp(base * distanceFactor * staminaFactor, 0.0, 1.0);
}

double passProbability(const Player& passer, double passDistance, double pressure01,
    int bestDefenderStat, double defenderDistToReceiver) {
    double base = passer.passing / 100.0;

    double distFactor = std::clamp(1.0 - (passDistance / 30.0), 0.2, 1.0);

    double pressureFactor = 1.0 - 0.4 * pressure01;

    double staminaFactor = 0.7 + 0.3 * passer.stamina;

    
    double defSkill = bestDefenderStat / 100.0;
    double defProximity = std::clamp(1.0 - (defenderDistToReceiver / 8.0), 0.0, 1.0);
    double interceptionPenalty = 1.0 - (0.4 * defSkill * defProximity);

    return std::clamp(base * distFactor * pressureFactor * staminaFactor * interceptionPenalty,
        0.05, 0.98);
}

double dribbleProbability(const Player& dribbler, double pressure01, int defenderStat) {
    double base = dribbler.dribbling / 100.0;

    double pressureFactor = 1.0 - 0.6 * pressure01;

    double staminaFactor = 0.5 + 0.5 * dribbler.stamina;

    double skillDiff = (dribbler.dribbling - defenderStat) / 100.0; 
    double contestFactor = 1.0 + 0.3 * skillDiff; 

    return std::clamp(base * pressureFactor * staminaFactor * contestFactor, 0.05, 0.90);
}

double tackleProbability(int defenderStat, double distanceToBall) {
    double base = defenderStat / 100.0;

    double distFactor = std::clamp(1.0 - (distanceToBall / 10.0), 0.1, 1.0);

    return std::clamp(base * distFactor, 0.05, 0.95);
}