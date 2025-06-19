//
// Created by mkowa on 02.04.2024.
//

#include "coinflip.hpp"

RNG *RNG::instance = nullptr;
std::mt19937 RNG::generator(current_time);
RNG *RNG::getInstance() {
    if(instance== nullptr)
    {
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
    return RNG::uniformDistribution(r1->generator);}
bool percentileRoll(int chance)
{
    auto r1 = RNG::getInstance();
    if(chance>=RNG::percentile(r1->generator)) return true;
    return false;
}

int RNG::randomIntBetweenInclusive(int from, int to) {
    auto r1 = RNG::getInstance();

    std::uniform_int_distribution dist(from,to);
    return dist(r1->generator);
}
// roll [0,to]
size_t RNG::randomSizeTBetweenInclusive(size_t to) {
    auto r1 = RNG::getInstance();

    std::uniform_int_distribution<size_t> dist(0,to);
    return dist(r1->generator);
}
