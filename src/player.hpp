//
// Created by mkowa on 03.06.2025.
//

#pragma once

#include "level.hpp"
#include "ecs.hpp"
#include "actor.hpp"
#include "combat.hpp"

//Singleton representing all player data: stats, position, loot etc. Shared across levels.
class Player {

    static std::shared_ptr<ActorComponent> player_actor;
    static std::shared_ptr<CombatComponent> player_combat;
    static std::shared_ptr<Entity> player_entity;

    static Player *instance;

    Player() {};

    Player(Player &other) = delete;

public:
    static bool alive;

    int score = 0;
    int level = 1;
    static int xp;
    bool isPlayerTurn = false;
    coordTuple player_pos = {-1, -1};

    static Player *getInstance();

    static void init();

    void processMove(coordTuple direction);

    static entity_id_type player_id;

    static void unload();

    void levelUp();
    void grantXP(int amt);



};



void doPlayerTurn(std::shared_ptr<ActorComponent> act);
