#pragma once
#include "Model/Player.h"

enum class Action {
    Pass,
    Dribble,
    Shoot
};

Action chooseAction(const Player& p, double distanceToGoal, double pressure01, int minute);