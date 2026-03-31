#pragma once
#include "Engine/Random.h"
#include <string>
#include <vector>

class Commentary {
private:
    Random& rng;

    std::string pick(const std::vector<std::string>& pool) {
        int idx = static_cast<int>(rng.next() * pool.size());
        if (idx >= static_cast<int>(pool.size())) idx = 0;
        return pool[idx];
    }

    static std::string fill(std::string tpl, const std::string& key, const std::string& val) {
        std::string token = "{" + key + "}";
        std::string::size_type pos = 0;
        while ((pos = tpl.find(token, pos)) != std::string::npos) {
            tpl.replace(pos, token.size(), val);
            pos += val.size();
        }
        return tpl;
    }

public:
    explicit Commentary(Random& r) : rng(r) {}

    std::string kickoff(const std::string& home, const std::string& away) {
        std::string line = pick({
            "And we're underway! {home} kick off against {away} here tonight.",
            "The referee blows the whistle and {home} get us started against {away}!",
            "Here we go! {home} versus {away} - the ball is rolling!",
            "The crowd roars as {home} kick off against {away}. Let's see what they've got.",
            "And it begins! A huge atmosphere as {home} take on {away}."
            });
        line = fill(line, "home", home);
        line = fill(line, "away", away);
        return line;
    }

    std::string halftime(const std::string& home, int hg,
        const std::string& away, int ag) {
        std::string score = home + " " + std::to_string(hg) +
            " - " + std::to_string(ag) + " " + away;
        std::string line = pick({
            "The referee blows for half time. {score}.",
            "And that's the break! {score} at the interval.",
            "Half time here - {score}. Plenty still to play for.",
            "We've reached the halfway mark. {score}."
            });
        return fill(line, "score", score);
    }

    std::string secondHalf() {
        return pick({
            "And we're back for the second half!",
            "The second forty-five is underway.",
            "Both teams are back out - here we go again.",
            "Right, second half - let's see who wants it more."
            });
    }

    std::string possession(const std::string& teamName, const std::string& player) {
        std::string line = pick({
            "{team} working the ball patiently... {player} has it now.",
            "{player} on the ball for {team}, looking for options.",
            "Nice passing from {team}. {player} picks it up in space.",
            "{team} keeping hold of possession. {player} driving them forward.",
            "{player} with the ball at his feet, {team} probing for an opening.",
            "Good shape from {team} here. {player} circulating the ball.",
            "{team} building from the back... it comes to {player}.",
            "{player} gets his head up for {team}, scanning the pitch."
            });
        line = fill(line, "team", teamName);
        line = fill(line, "player", player);
        return line;
    }

    std::string attacking(const std::string& teamName, const std::string& player) {
        std::string line = pick({
            "Danger here! {player} carries it forward for {team}!",
            "{team} are flooding forward - {player} is at the heart of it!",
            "This is promising for {team}! {player} surging into the box area!",
            "{player} picks up speed for {team} - they smell an opportunity!",
            "The crowd is on its feet! {team} pouring forward through {player}!",
            "{team} on the attack now! {player} driving into dangerous territory!",
            "Here's a chance building for {team}! {player} is in acres of space!"
            });
        line = fill(line, "team", teamName);
        line = fill(line, "player", player);
        return line;
    }

    std::string shotAttempt(const std::string& player, int distMeters) {
        std::string d = std::to_string(distMeters);
        std::string line;
        if (distMeters <= 10) {
            line = pick({
                "{player} pulls the trigger from close range!",
                "{player} lets fly! Point blank!",
                "He SHOOTS! {player} from just {dist} metres out!",
                "{player} with a fierce strike from inside the box!"
                });
        }
        else {
            line = pick({
                "{player} has a go from {dist} metres!",
                "{player} tries his luck from distance!",
                "Speculative effort from {player} - about {dist} metres out!",
                "{player} winds up and fires from {dist} metres!"
                });
        }
        line = fill(line, "player", player);
        line = fill(line, "dist", d);
        return line;
    }

    std::string goal(const std::string& scorer, const std::string& teamName,
        int homeGoals, int awayGoals,
        const std::string& homeName, const std::string& awayName) {
        std::string score = homeName + " " + std::to_string(homeGoals) +
            " - " + std::to_string(awayGoals) + " " + awayName;
        std::string line = pick({
            "GOOOAAAL!! {player} scores for {team}!! {score}!",
            "IT'S IN!! {player} finds the back of the net! {score}!",
            "WHAT A FINISH! {player}!! The crowd erupts! {score}!",
            "GET IN! {player} makes no mistake! {team} take the lead change - {score}!",
            "BRILLIANT! {player} buries it for {team}! {score}!",
            "HE'S DONE IT! {player}! Scenes here! {score}!"
            });
        line = fill(line, "player", scorer);
        line = fill(line, "team", teamName);
        line = fill(line, "score", score);
        return line;
    }

    std::string shotSaved(const std::string& shooter) {
        std::string line = pick({
            "Good save! The keeper denies {player}!",
            "Saved! {player}'s effort is pushed away!",
            "The goalkeeper gets down well to stop {player}'s shot!",
            "No luck for {player} - the keeper was equal to it!",
            "What a stop! {player} can't believe it!"
            });
        return fill(line, "player", shooter);
    }

    std::string shotMissed(const std::string& shooter) {
        std::string line = pick({
            "{player}'s shot flies wide! He'll be disappointed with that.",
            "Over the bar from {player}! So close!",
            "{player} drags it wide of the post. Not his best effort.",
            "Off target from {player} - the crowd groans."
            });
        return fill(line, "player", shooter);
    }

    std::string passComplete(const std::string& from, const std::string& to) {
        std::string line = pick({
            "{from} slides it through to {to}. Lovely ball.",
            "{from} finds {to} with a crisp pass.",
            "Good vision from {from} - picks out {to} nicely.",
            "{from} to {to}, the pass is weighted perfectly.",
            "Neat interplay - {from} threads it to {to}."
            });
        line = fill(line, "from", from);
        line = fill(line, "to", to);
        return line;
    }

    std::string passIntercepted(const std::string& passer, const std::string& interceptor) {
        std::string line = pick({
            "Intercepted! {passer}'s pass is cut out by {interceptor}!",
            "Read like a book! {interceptor} steps in and picks off {passer}'s pass!",
            "Loose ball from {passer} - {interceptor} pounces on it!",
            "{interceptor} with the interception! {passer} got it wrong there.",
            "Sloppy from {passer} - {interceptor} reads it all the way!"
            });
        line = fill(line, "passer", passer);
        line = fill(line, "interceptor", interceptor);
        return line;
    }

    std::string dribbleSuccess(const std::string& player) {
        std::string line = pick({
            "{player} twists past his man! Brilliant footwork!",
            "Oh, lovely skill from {player}! He's beaten his defender!",
            "{player} drops a shoulder and glides past! Unstoppable!",
            "Silky stuff from {player} - he's left the defender for dead!",
            "{player} with a burst of pace - he's through!"
            });
        return fill(line, "player", player);
    }

    std::string dribbleTackled(const std::string& dribbler, const std::string& tackler) {
        std::string line = pick({
            "Crunching tackle! {tackler} stops {dribbler} in his tracks!",
            "{tackler} wins the ball cleanly from {dribbler}!",
            "Going nowhere! {dribbler} is dispossessed by {tackler}!",
            "Great defending from {tackler} - {dribbler} loses out!",
            "{tackler} slides in and takes the ball off {dribbler}!"
            });
        line = fill(line, "dribbler", dribbler);
        line = fill(line, "tackler", tackler);
        return line;
    }

    std::string looseballWon(const std::string& winner, const std::string& teamName) {
        std::string line = pick({
            "{winner} wins a loose ball for {team}. Change of possession.",
            "{team} win it back! {winner} with the recovery.",
            "Scrappy play there - {winner} comes away with it for {team}.",
            "{winner} reads the play and picks up possession for {team}.",
            "Turnover! {winner} latches onto a stray ball for {team}."
            });
        line = fill(line, "winner", winner);
        line = fill(line, "team", teamName);
        return line;
    }

    std::string underPressure(const std::string& player, const std::string& defTeam) {
        std::string line = pick({
            "{player} is being closed down fast by the {team} press!",
            "Pressure on {player}! {team} are all over him!",
            "{team} swarming around {player} - he needs to get rid of it!",
            "No time on the ball for {player} - {team} pressing hard!"
            });
        line = fill(line, "player", player);
        line = fill(line, "team", defTeam);
        return line;
    }

    std::string fulltime(const std::string& home, int hg,
        const std::string& away, int ag) {
        std::string score = home + " " + std::to_string(hg) +
            " - " + std::to_string(ag) + " " + away;
        std::string line;
        if (hg > ag) {
            line = pick({
                "And that's it! Full time! {home} take the three points! {score}.",
                "It's all over! A deserved win for {home}! {score}.",
                "The final whistle goes! {score}. Great result for {home}!"
                });
            line = fill(line, "home", home);
        }
        else if (ag > hg) {
            line = pick({
                "Full time! {away} come away with the victory! {score}.",
                "And it's over! {away} take all three points! {score}.",
                "The whistle blows! {score}. {away} will be delighted!"
                });
            line = fill(line, "away", away);
        }
        else {
            line = pick({
                "Full time! {score}. Honours even - a fair result.",
                "It ends level! {score}. Both teams can hold their heads high.",
                "The final whistle - {score}. A draw feels about right."
                });
        }
        return fill(line, "score", score);
    }
};