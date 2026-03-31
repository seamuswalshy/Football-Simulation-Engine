#include "TestHarness.h"
#include "Simulation/Probability.h"
#include "Simulation/Decision.h"
#include "Engine/Random.h"

namespace {
Player mkPlayer(int pass, int shoot, int drib, int def, double stam = 1.0) {
    Player p; p.name = "T";
    p.passing = pass; p.shooting = shoot;
    p.dribbling = drib; p.defending = def; p.stamina = stam;
    return p;
}
}

//Shot probability

TEST(Shot_CloserIsBetter) {
    auto p = mkPlayer(60, 80, 60, 40);
    ASSERT_GT(shotProbability(p, 5.0), shotProbability(p, 30.0));
}

TEST(Shot_StaminaMatters) {
    ASSERT_GT(shotProbability(mkPlayer(60,80,60,40, 1.0), 12.0),
              shotProbability(mkPlayer(60,80,60,40, 0.3), 12.0));
}

TEST(Shot_Clamped_0_1) {
    double hi = shotProbability(mkPlayer(99,100,99,99), 0.0);
    double lo = shotProbability(mkPlayer(60, 0, 60,40, 0.1), 50.0);
    ASSERT_LE(hi, 1.0);  ASSERT_GE(lo, 0.0);
}

//Pass probability

TEST(Pass_PressureReducesSuccess) {
    auto p = mkPlayer(80, 50, 60, 40);
    ASSERT_GT(passProbability(p, 10.0, 0.1, 50, 10.0),
              passProbability(p, 10.0, 0.9, 50, 10.0));
}

TEST(Pass_NearbyDefenderReducesSuccess) {
    auto p = mkPlayer(80, 50, 60, 40);
    ASSERT_GT(passProbability(p, 10.0, 0.2, 50, 15.0),
              passProbability(p, 10.0, 0.2, 95,  1.0));
}

//Dribble probability

TEST(Dribble_StrongerDefender_Harder) {
    auto p = mkPlayer(60, 60, 75, 40);
    ASSERT_GT(dribbleProbability(p, 0.3, 40),
              dribbleProbability(p, 0.3, 92));
}

//Tackle probability

TEST(Tackle_CloserIsBetter) {
    ASSERT_GT(tackleProbability(75, 1.0), tackleProbability(75, 9.0));
}

//Decision logic

TEST(Decision_Kickoff_AlwaysPass) {
    ASSERT_EQ(chooseAction(mkPlayer(80,90,90,50), 10.0, 0.1, 1), Action::Pass);
}

TEST(Decision_ShootsWhenClose_GoodShooter_LowPressure) {
    ASSERT_EQ(chooseAction(mkPlayer(60,85,60,40), 12.0, 0.3, 30), Action::Shoot);
}

TEST(Decision_PassesUnderHighPressure) {
    ASSERT_EQ(chooseAction(mkPlayer(60,85,60,40), 12.0, 0.85, 30), Action::Pass);
}

TEST(Decision_DribblesWhenSkilled_LowPressure) {
    ASSERT_EQ(chooseAction(mkPlayer(60,50,80,40), 30.0, 0.3, 50), Action::Dribble);
}

//Statistical sanity

TEST(Shot_MonteCarloMatchesFormula) {
    auto p = mkPlayer(60, 80, 60, 40);
    double prob = shotProbability(p, 12.0);
    Random rng(42);
    int hits = 0;
    for (int i = 0; i < 10000; ++i)
        if (rng.chance(prob)) ++hits;
    ASSERT_NEAR(static_cast<double>(hits) / 10000, prob, 0.05);
}

#ifdef TEST_SIMULATION_MAIN
int main() {
    std::cout << "\n  Simulation Tests\n  ----------------\n";
    return RUN_ALL_TESTS();
}
#endif
