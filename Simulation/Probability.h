#pragma once
#include "Model/Player.h"

double shotProbability(const Player& shooter, double distanceToGoal);


double passProbability(const Player& passer, double passDistance, double pressure01,
    int bestDefenderStat, double defenderDistToReceiver);


double dribbleProbability(const Player& dribbler, double pressure01, int defenderStat);

double tackleProbability(int defenderStat, double distanceToBall);