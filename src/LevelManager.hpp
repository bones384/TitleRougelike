//
// Created by mkowa on 20.06.2025.
//

#pragma once

#include "ecs.hpp"
#include "player.hpp"

struct Stage {
    std::pair<int, int> dimensions = {30, 30};
    int room_density = 600;
    int enemy_points = 10;
    int extraConnectorChance = 20;
    int roomExtraSize = 3;
    int roomMinSize = 2;
    int windingPercent = 20;
    int min_room_count = 3;
};

Generator getGenFromStage(Stage &s);

class LevelManager {
private:
    static std::vector<Stage> stages;
    static LevelManager *instance;

    LevelManager() {};

    LevelManager(LevelManager &other) = delete;

public:
    int stage = 0;
    bool stage_complete = false;
    int seed;

    void next_stage();

    static LevelManager *getInstance();
};

