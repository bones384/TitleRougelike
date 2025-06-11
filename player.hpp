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
    bool isPlayerTurn = false;
    sf::Vector2i player_pos = {-1, -1};

    static Player *getInstance();

    static void init(entity_id_type &id);

    void move(coordTuple offset) {
        Level::getInstance()->at(player_pos)->what = '.';

        player_pos.x += offset.x;
        player_pos.y += offset.y;

        if (player_pos.x < 0 or player_pos.x >= Level::getInstance()->width) player_pos.x -= offset.x;
        if (player_pos.y < 0 or player_pos.y >= Level::getInstance()->height) player_pos.y -= offset.y;

        Level::getInstance()->at(player_pos)->what = '@';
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