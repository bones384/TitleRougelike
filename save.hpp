//
// Created by mkowa on 21.06.2025.
//

#pragma once

#include <fstream>
#include <filesystem>
#include "LevelManager.hpp"
#include "enemy_types.hpp"
#include "combat.hpp"
#include "coinflip.hpp"
#include "astar.hpp"
#include "player.hpp"
#include "actor.hpp"
#include "level.hpp"
#include "ecs.hpp"
#include <ranges>
#include <iostream>
//? If trying to load save but no save present, return a fail?
struct Save
{
    std::array<uint32_t, 625> SEED;
    int HP;
    int MAX_HP;
    int MIN_DMG;
    int MAX_DMG;
    int DEFENSE;
    int EVASION;
    int XP;
    int LEVEL;
    int SAVE_STAGE_NO;
    int SCORE;
    //  Function for Serialization
    void serialize()
    {        auto root = std::filesystem::current_path().parent_path();

       std::filesystem::create_directory(root/"sv");
        auto savepath = (root / "sv" / "sv.sav");
        std::ofstream file(savepath, std::ios::binary);
        if (!file.is_open()) {
            std::cerr
                    << "Error: Failed to open file for writing."
                    << std::endl;
            return;
        }
        file.write(reinterpret_cast<const char*>(this),
                   sizeof(*this));
        file.close();
        std::cout << "Object serialized successfully." << std::endl;
    }

    //  Function for Deserialization
    static Save deserialize()
    {
        auto root = std::filesystem::current_path();
        auto savepath = root / ".." / "sv" /"sv.sav";
        Save obj;
        std::ifstream file(savepath, std::ios::binary);
        if (!file.is_open()) {
            std::cerr
                    << "Error: Failed to open file for reading."
                    << std::endl;
            return obj;
        }
        file.read(reinterpret_cast<char*>(&obj),
                  sizeof(obj));
        file.close();
        std::cout << "Object deserialized successfully." << std::endl;
        return obj;
    }
};

