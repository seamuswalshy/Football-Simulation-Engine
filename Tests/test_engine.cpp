#include "TestHarness.h"
#include "Engine/Random.h"
#include "Engine/Match.h"

namespace {
Team mkTeam(const std::string& name) {
    auto mp = [&](const std::string& n, int pa, int sh, int dr, int de) {
        Player p; p.name = n;
        p.passing = pa; p.shooting = sh; p.dribbling = dr; p.defending = de;
        return p;
    };
    Team t; t.name = name;
    t.players = {
        mp(name+"_GK", 60,30,40,80), mp(name+"_CB1",65,40,50,82),
        mp(name+"_CB2",62,35,45,78), mp(name+"_FW1",72,85,80,35),
        mp(name+"_FW2",70,78,82,38)
    };
    return t;
}
}

//Random 

TEST(Random_OutputInRange) {
    Random rng(123);
    for (int i = 0; i < 500; ++i) {
        double v = rng.next();
        ASSERT_GE(v, 0.0); ASSERT_LT(v, 1.0);
    }
}

TEST(Random_SameSeed_SameSequence) {
    Random a(42), b(42);
    for (int i = 0; i < 50; ++i)
        ASSERT_NEAR(a.next(), b.next(), 1e-15);
}

TEST(Random_Chance_RoughlyCorrect) {
    Random rng(7);
    int hits = 0;
    for (int i = 0; i < 10000; ++i)
        if (rng.chance(0.5)) ++hits;
    ASSERT_NEAR(static_cast<double>(hits) / 10000, 0.5, 0.05);
}

//Match integration 

TEST(Match_90Minutes_NoCrash) {
    Match m(mkTeam("Home"), mkTeam("Away"), false);
    m.simulate();
    ASSERT_FALSE(m.ballCarrier().name.empty());
}

TEST(Match_BallStaysInBounds) {
    Match m(mkTeam("H"), mkTeam("A"), false);
    m.simulate();
    Vec2 bp = m.getBallPosition();
    ASSERT_GE(bp.x, 0.0); ASSERT_LE(bp.x, 36.5);
    ASSERT_GE(bp.y, 0.0); ASSERT_LE(bp.y, 27.5);
}

#ifdef TEST_ENGINE_MAIN
int main() {
    std::cout << "\n  Engine Tests\n  ------------\n";
    return RUN_ALL_TESTS();
}
#endif
