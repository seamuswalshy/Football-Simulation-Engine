FootballSim

A text-based football match simulator written in C++17. Simulates a full 90-minute match with real-time commentary, tactical player movement, and probability-driven outcomes for passes, dribbles, shots, and tackles.

Features

Real-time pacing - the match unfolds with timed delays between events, simulating a live broadcast
Commentary system - randomised broadcast-style lines for every event (goals, passes, dribbles, tackles, interceptions, pressure, build-up play)
Probability engine - shot, pass, dribble, and tackle outcomes are driven by player stats, distance, stamina, and defensive pressure
Tactical movement - players move each minute based on their role: attackers push forward, defensive anchors hold shape, pressers close down the ball carrier
Pressure model - factors in nearest defender distance, defender quality, and crowding within 2m/4m radii
Stamina system - players tire over 90 minutes, reducing accuracy and success rates
Half-time and full-time - match structure with interval commentary and a final scoreboard
Unit tested - 21 tests covering probability functions, decision logic, model defaults, RNG, and full match integration

Project Structure

FootballSim/
├── main.cpp                    # Entry point - creates teams and runs a match
│
├── Engine/
│   ├── Match.h / Match.cpp     # Core match loop, movement, action resolution
│   └── Random.h                # Mersenne Twister RNG wrapper
│
├── Model/
│   ├── Player.h                # Player struct (stats, position, stamina)
│   └── Team.h                  # Team struct (name, players, goals)
│
├── Simulation/
│   ├── Commentary.h            # Randomised broadcast commentary (header-only)
│   ├── Decision.h / .cpp       # Action selection logic (shoot/pass/dribble)
│   └── Probability.h / .cpp    # Outcome probability calculations
│
└── Tests/
    ├── TestHarness.h           # Lightweight test framework (header-only)
    ├── test_model.cpp          # Model struct tests
    ├── test_simulation.cpp     # Probability + decision logic tests
    ├── test_engine.cpp         # RNG + match integration tests
    └── run_all.cpp             # Runs the full test suite

Building

Requires a C++17 compiler. No external dependencies.


The match plays out in real time with ~1 second between events. Goals get a longer pause. The output includes a scoreboard at kick-off, half-time, and full time.


How It Works

Each simulated minute follows this sequence:

1. Move - all players reposition based on tactical roles (attacker, anchor, presser, shield)
2. Stamina drain - every player loses stamina; the ball carrier loses extra
3. Random turnover - 4% chance of an off-the-ball interception
4. Decision - the ball carrier chooses to shoot, pass, or dribble based on distance to goal, pressure, and their stats
5. Resolution - the action outcome is rolled against a probability that factors in the relevant player stats, defender quality, and stamina
6. Commentary - a randomised line is printed describing what happened

Probability Model

Each outcome function produces a value between 0 and 1:

- Shots - based on shooting skill, distance to goal , and stamina
- Passes - based on passing skill, pass distance, pressure on the passer, and the nearest defender's skill/proximity to the receiver
- Dribble - based on dribbling skill vs defender skill, pressure, and stamina
- Tackles - based on defending skill and distance to the ball

Decision Logic

The ball carrier's choice follows a priority chain:

- Minute 1 → always pass (kick-off)
- Within 18m of goal + shooting ≥ 70 + pressure < 0.7 → shoot
- Pressure > 0.75 → pass (relieve pressure)
- Pressure < 0.5 + dribbling ≥ 75 → dribble
- Default → pass



Players with defending ≥ 75 act as defensive anchors (hold position), while others push forward as attackers. On defense, players with defending ≥ 70 press the ball carrier.
