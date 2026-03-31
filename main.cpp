#include "Engine/Match.h"
#include "Model/Team.h"
#include <iostream>


Team createArsenal() {
    Team team;
    team.name = "Arsenal";

    team.players.push_back({ "Saka", 80, 85, 84, 40 });
    team.players.push_back({ "Odegaard", 90, 78, 82, 50 });
    team.players.push_back({ "Martinelli", 75, 82, 88, 45 });
    team.players.push_back({ "Rice", 82, 70, 70, 88 });

    return team;
}

Team createChelsea() {
    Team team;
    team.name = "Chelsea";

    team.players.push_back({ "Palmer", 80, 85, 84, 40 });
    team.players.push_back({ "Jackson", 90, 78, 82, 50 });
    team.players.push_back({ "Sterling", 75, 82, 88, 45 });
    team.players.push_back({ "Caicedo", 82, 70, 70, 88 });

    return team;
}

int main() {

    Team arsenal = createArsenal();
    Team chelsea = createChelsea();

    Match match(arsenal, chelsea);
    match.simulate();

    std::cout << "\nPress Enter to exit...";
    std::cin.get();

    return 0;
}
