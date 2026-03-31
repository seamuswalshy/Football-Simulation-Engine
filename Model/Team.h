#pragma once
#include <string>
#include <vector>
#include "Model/Player.h"

struct Team {
    std::string name;
    std::vector<Player> players;

    int goals = 0;
};
