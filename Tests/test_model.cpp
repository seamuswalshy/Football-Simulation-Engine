#include "TestHarness.h"
#include "Model/Player.h"
#include "Model/Team.h"

TEST(Vec2_DefaultsToOrigin) {
    Vec2 v;
    ASSERT_NEAR(v.x, 0.0, 1e-9);
    ASSERT_NEAR(v.y, 0.0, 1e-9);
}

TEST(Player_SaneDefaults) {
    Player p;
    ASSERT_NEAR(p.stamina, 1.0, 1e-9);
    ASSERT_FALSE(p.hasBall);
}

TEST(Team_StartsEmpty_ZeroGoals) {
    Team t;
    ASSERT_EQ(t.goals, 0);
    ASSERT_TRUE(t.players.empty());
}

TEST(Team_PlayersAreMutable) {
    Team t;
    Player p; p.name = "A"; p.stamina = 1.0;
    t.players.push_back(p);
    t.players[0].stamina = 0.5;
    ASSERT_NEAR(t.players[0].stamina, 0.5, 1e-9);
}

#ifdef TEST_MODEL_MAIN
int main() {
    std::cout << "\n  Model Tests\n  -----------\n";
    return RUN_ALL_TESTS();
}
#endif
