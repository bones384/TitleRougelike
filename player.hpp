//
// Created by mkowa on 03.06.2025.
//

#pragma once

#include "level.hpp"
#include "ecs.hpp"

//Singleton representing all player data: stats, position, loot etc. Shared across levels.
class Player {


    static Player *instance;

    Player() {};

    Player(Player &other) = delete;

public:

    int maxhp = 20;
    int hp = 20;

    int score = 0;
    int xp = 0;

    int dmg_min = 1;
    int dmg_max = 5;

    bool isPlayerTurn = false;
    coordTuple player_pos = {-1, -1};

    static Player *getInstance();

    static void init(entity_id_type &id);

    void processMove(coordTuple direction) {
        auto level = Level::getInstance();
        auto target_pos = player_pos+direction;
        // 1) is target out of bounds? If so, don't do anything
        if(level->outOfBounds(target_pos)) return;
        auto target_tile = (level->at(target_pos));
        // 2) is there an entity on the target tile?
        if(!target_tile->entities_on_tile.empty())
        {
            // if so, what kind? if enemy, attack then try to move, if item, pick up, etc.
            isPlayerTurn = false;
            return;
        }
        // try to move into the tile (if you killed something you can takie it's place
        if(!target_tile->blocks_walking)
        {
            player_pos = target_pos;
            // Is it the exit? Update to ask for confirmation of descent
            if(target_tile->type==tile_types::stair_down)
            {
                // We're leaving! Reset ECS and Level to only contain the bare minimum,
                // generate new level, move player
                //TODO: Move to a custom "Next level" function, part of a level handler with different level types?
                level->reset();
                level->generate(65,35);
                player_pos=level->entrance;
                score+=1000;
            }
            isPlayerTurn = false;
            return;
        }
    }

    static entity_id_type player_id;
};

entity_id_type Player::player_id = 0;
Player *Player::instance = nullptr;

Player *Player::getInstance() {
    if (instance == nullptr) {
        throw std::runtime_error("Attempting to get instance of non initiaised player!");
    }
    return instance;
}

void Player::init(entity_id_type &id) {
    if (instance == nullptr) {

        instance = new Player;
        player_id = id;
    }
}