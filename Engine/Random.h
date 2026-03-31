#pragma once
#include <random>

class Random {
private:
    std::mt19937 rng;

public:
    Random() : rng(std::random_device{}()) {}

    Random(int seed) : rng(seed) {}

    double next() {
        std::uniform_real_distribution<double> dist(0.0, 1.0);
        return dist(rng);
    }

    bool chance(double probability) {
        return next() < probability;
    }
};