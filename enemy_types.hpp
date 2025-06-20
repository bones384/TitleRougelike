//
// Created by mkowa on 20.06.2025.
//

#pragma once

#include "enemy.hpp"

void registerEnemies() {
    EnemyFactory::registerType("tax_evasion", {
            .max_health = 5,
            .damage = {1, 2},
            .defense = 0,
            .type = entity_types::enemy,
            .sprite = entity_sprites::tax_evasion,
            .energy_per_turn = 3,
            .evasion = 5, //%
            .onDeath = [](const std::shared_ptr<CombatComponent> &) {
                std::cout << "The guy has died :(\n";
            },
            .brain = basicEnemyBrain
    });
}