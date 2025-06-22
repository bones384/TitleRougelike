//
// Created by mkowa on 20.06.2025.
//

#pragma once

#include <utility>
#include "entity.hpp"
#include "combat.hpp"
#include "player.hpp"
#include <memory>

void basicEnemyBrain(std::shared_ptr<ActorComponent> act);

struct EnemyBlueprint {

    int cost = 1;
    int max_health = 0;
    std::pair<int, int> damage = {0, 0};
    int defense = 0;
    entity_types type = entity_types::none;
    entity_sprites sprite = entity_sprites::none;
    int energy_per_turn = 0;
    int evasion = 0;
    std::function<void(std::shared_ptr<CombatComponent>)> onDeath = [](
            std::shared_ptr<CombatComponent> ptr) { return; };
    std::function<void(std::shared_ptr<ActorComponent>)> brain = basicEnemyBrain;
    std::function<void(entity_id_type)> onDiscovered = [](entity_id_type id) { return; };
};


class EnemyFactory {
public:
    static void registerType(const std::string &name, const EnemyBlueprint &blueprint);

    static std::shared_ptr<Entity> spawn(const std::string &name, const coordTuple &pos);


    static std::unordered_map<std::string, EnemyBlueprint> map;
};
