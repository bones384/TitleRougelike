//
// Created by mkowa on 21.06.2025.
//
#include "enemy_types.hpp"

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
            .onDiscovered = [](entity_id_type id) {
                std::cout << "Tax Evasion became alerted to your presence!\n";
                ActorSystem::getInstance()->wakeEntity(id);
            }
    });
    EnemyFactory::registerType("job_application", {
            .cost = 3,
            .max_health = 6,
            .damage = {1, 3},
            .defense = 0,
            .type = entity_types::enemy,
            .sprite = entity_sprites::job_application,
            .energy_per_turn = 8,
            .evasion = 66, //%
            .onDeath = [](const std::shared_ptr<CombatComponent> &) {
                std::cout << "Job Application did not pass the interview.\n";
                Player::getInstance()->grantXP(1);
            },
            .brain = basicEnemyBrain,
            .onDiscovered = [](entity_id_type id) {
                std::cout << "Job Application approaches silently...\n";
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
            .onDiscovered = [](entity_id_type id) {
                std::cout << "The carrot druid approaches!\n";
                ActorSystem::getInstance()->wakeEntity(id);

            }
    });
    EnemyFactory::registerType("boxtopus", {
            .cost = 3,
            .max_health = 5,
            .damage = {1, 2},
            .defense = 0,
            .type = entity_types::enemy,
            .sprite = entity_sprites::boxtopus,
            .energy_per_turn = 7,
            .evasion = 25, //%
            .onDeath = [](const std::shared_ptr<CombatComponent> &) {
                std::cout << "The boxtopus was turned to sushi!\n";
                Player::getInstance()->grantXP(2);
            },
            .brain = basicEnemyBrain,
            .onDiscovered = [](entity_id_type id) {
                std::cout << "The boxtopus challenges you to a duel!\n";
                ActorSystem::getInstance()->wakeEntity(id);

            }
    });
    EnemyFactory::registerType("samurai", {
            .cost = 7,
            .max_health = 8,
            .damage = {3, 5},
            .defense = 3,
            .type = entity_types::enemy,
            .sprite = entity_sprites::samurai,
            .energy_per_turn = 3,
            .evasion = 15, //%
            .onDeath = [](const std::shared_ptr<CombatComponent> &) {
                std::cout << "The samurai's honour was tarnished!\n";
                Player::getInstance()->grantXP(2);
            },
            .brain = basicEnemyBrain,
            .onDiscovered = [](entity_id_type id) {
                std::cout << "The samurai draws his sword!\n";
                ActorSystem::getInstance()->wakeEntity(id);

            }
    });
}
