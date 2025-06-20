//
// Created by mkowa on 20.06.2025.
//

#pragma once

#include "enemy.hpp"

void registerEnemies() {
    EnemyFactory::registerType("tax_evasion", {
            .cost = 1,
            .max_health = 5,
            .damage = {1, 2},
            .defense = 0,
            .type = entity_types::enemy,
            .sprite = entity_sprites::tax_evasion,
            .energy_per_turn = 3,
            .evasion = 5, //%
            .onDeath = [](const std::shared_ptr<CombatComponent> &) {
                std::cout << "Tax Evasion perished!\n";
                Player::getInstance()->grantXP(1);
            },
            .brain = basicEnemyBrain,
            .onDiscovered = [] (entity_id_type id) {
             std::cout<<"Tax Evasion became alerted to your presence!\n";
             ActorSystem::getInstance()->wakeEntity(id);
            }
    });
    EnemyFactory::registerType("carrot_druid", {
            .cost = 2,
            .max_health = 7,
            .damage = {2, 3},
            .defense = 1,
            .type = entity_types::enemy,
            .sprite = entity_sprites::carrot_druid,
            .energy_per_turn = 4,
            .evasion = 10, //%
            .onDeath = [](const std::shared_ptr<CombatComponent> &) {
                std::cout << "Carrot Druid is no more!\n";
                Player::getInstance()->grantXP(2);
            },
            .brain = basicEnemyBrain,
            .onDiscovered = [] (entity_id_type id) {
                std::cout<<"The carrot druid approaches!\n";
                ActorSystem::getInstance()->wakeEntity(id);

            }
    });
}