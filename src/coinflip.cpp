//
// Created by mkowa on 02.04.2024.
//

#include "coinflip.hpp"

RNG *RNG::instance = nullptr;

RNG *RNG::getInstance() {
    if (instance == nullptr) {
        instance = new RNG;
    }
    return instance;
}

void RNG::setSeed(int seed) {
    auto r1 = RNG::getInstance();
    r1->generator.seed(seed);
}

std::uniform_int_distribution<> RNG::uniformDistribution{0, 1};
std::uniform_int_distribution<> RNG::percentile{1, 100};

bool flipCoin() {
    auto r1 = RNG::getInstance();
    return RNG::uniformDistribution(r1->generator);
}
bool flipCoin(std::mt19937 &other) {
    return RNG::uniformDistribution(other);
}
bool percentileRoll(int chance) {
    auto r1 = RNG::getInstance();
    if (chance >= RNG::percentile(r1->generator)) return true;
    return false;
}
