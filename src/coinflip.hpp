//
// Created by mkowa on 02.04.2024.
// ... And updated June 2025!
//

#pragma once

#include <random>
#include <chrono>
#include <concepts>

#define current_time std::chrono::system_clock::now().time_since_epoch().count()

/**
 * @brief Klasa reprezentująca generator liczb losowych
 */
class RNG {
    RNG() {};

public:
    std::mt19937 generator;

    static std::uniform_int_distribution<> percentile;
    static std::uniform_int_distribution<> uniformDistribution;
    static RNG *instance;

    static RNG *getInstance();

    static void setSeed(int seed);

    friend bool flipCoin();

    friend bool percentileRoll(int chance);
};


template<typename T>
T randomBetweenInclusive(T bound1, T bound2 = 0);

template<typename T>
requires (std::integral<T>)
T randomBetweenInclusive(T bound1, T bound2 = 0) {
    if (bound2 < bound1) std::swap(bound1, bound2);

    auto r1 = RNG::getInstance();  // assumed to provide `r1->generator`

    std::uniform_int_distribution<T> dist(bound1, bound2);  // Inclusive by default
    return dist(r1->generator);

}

template<typename T>
requires (std::floating_point<T>)
T randomBetweenInclusive(T bound1, T bound2 = 0) {
    if (bound2 < bound1) std::swap(bound1, bound2);

    auto r1 = RNG::getInstance();  // assumed to provide `r1->generator`

    std::uniform_real_distribution<T> dist(bound1, std::nextafter(bound2, std::numeric_limits<T>::max()));
    return dist(r1->generator);
}


/**
 * @brief Funkcja symulująca rzut monetą
 * @return 1 lub 0, z równym prawdopodobieństwem
 */
bool flipCoin();
bool flipCoin(std::mt19937 &other);
/**
 * @brief Funkcja symulująca próbę o podanym prawdopodobieństwie sukcesu
 * @param chance szansa na sukces
 * @return 1 przy sukcesie, 0 jeśli próba się nie powiodła
 */
bool percentileRoll(int chance);

