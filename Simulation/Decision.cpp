#include "Simulation/Decision.h"
#include <algorithm>

Action chooseAction(const Player& p, double distanceToGoal, double pressure01, int minute) {
    pressure01 = std::clamp(pressure01, 0.0, 1.0);

    if (minute == 1)
        return Action::Pass;

    if (distanceToGoal < 18.0 && p.shooting >= 70 && pressure01 < 0.7)
        return Action::Shoot;

    if (pressure01 > 0.75)
        return Action::Pass;

    if (pressure01 < 0.5 && p.dribbling >= 75)
        return Action::Dribble;

    return Action::Pass;
}