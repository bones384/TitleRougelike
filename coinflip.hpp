//
// Created by mkowa on 02.04.2024.
//

#pragma once
#include <random>
#include <chrono>
#define current_time std::chrono::system_clock::now().time_since_epoch().count()

    /**
     * @brief Klasa reprezentująca generator liczb losowych seedowany w momencie konstrukcji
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
        friend int randomIntBetweenInclusive(int from, int to);
        friend size_t randomSizeTBetweenInclusive(size_t to);
    };

int randomIntBetweenInclusive(int from, int to);
size_t randomSizeTBetweenInclusive(size_t to);

    /**
     * @brief Funkcja symulująca rzut monetą
     * @return 1 lub 0, z równym prawdopodobieństwem
     */
        bool flipCoin();
        /**
         * @brief Funkcja symulująca próbę o podanym prawdopodobieństwie sukcesu
         * @param chance szansa na sukces
         * @return 1 przy sukcesie, 0 jeśli próba się nie powiodła
         */
        bool percentileRoll(int chance);

