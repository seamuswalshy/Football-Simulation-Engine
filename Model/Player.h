#pragma once
#include <string>

struct Vec2 {
    double x = 0.0;
    double y = 0.0;
};

struct Player {
    std::string name;

    int passing;
    int shooting;
    int dribbling;
    int defending;

    double stamina = 1.0;

    Vec2 pos{};
    bool hasBall = false;  //for future pitch renderer
};