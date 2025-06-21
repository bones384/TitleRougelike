//
// Created by mkowa on 19.06.2025.
//

#pragma once

#include "ecs.hpp"
#include "entity.hpp"
#include "coinflip.hpp"
#include "actor.hpp"

struct CombatComponent : public Component {
    bool alive = true;

    int max_health;

    int min_dmg;
    int max_dmg;

    int defense;
    int health;
    int evasion;

    int xp_on_death;

    std::function<void(std::shared_ptr<CombatComponent>)> onDeath;

    CombatComponent(entity_id_type &ide, int hp, std::pair<int, int> dmg, int ac, int ev,
                    std::optional<std::function<void(std::shared_ptr<CombatComponent>)>> deathfunc = {}) :
            health(hp), max_health(hp), defense(ac), evasion(ev),
            min_dmg(dmg.first), max_dmg(dmg.second),
            Component(ide) {
        if (deathfunc.has_value()) onDeath = deathfunc.value();
        else
            onDeath = [this](std::shared_ptr<CombatComponent> cmp) {
                std::cout << "I'm the combat component for entity  " << id << " and i've died!\n";
            };
    }

    void take_damage(int &amount) {
        std::cout << "Entity " << id << " took " << amount << "damage!\n";
        health -= amount;
        std::cout << "Now health = " << health << '\\' << max_health << "\n";

        if (health <= 0) {
            // We're dead!
            alive = false;
            ActorSystem::getInstance()->unwakeEntity(id);

        }
        // We're good
    }

    void heal(int &amount) {
        health += amount;
        if (health > max_health) {
            // We're dead!
            health = max_health;
        }
        // We're good
    }
};

class CombatSystem : public Registry::System {
    static CombatSystem *instance;

    CombatSystem(Registry *ptr) : Registry::System(ptr) {}

    CombatSystem(CombatSystem &other) = delete;

public:


    void update() override;

    static CombatSystem *getInstance();

    static void init(Registry *reg);

    void damage(entity_id_type &attacker, entity_id_type &target) {
        std::cout << attacker << " is attempting to attack " << target << "!\n";
        auto x = *reg->getComponentDataArray<CombatComponent>();
        auto attacker_comp = x.ifContainsGet(attacker);
        auto target_comp = x.ifContainsGet(target);
        if (!attacker_comp.has_value() or !target_comp.has_value())
            throw std::runtime_error("An invalid entity was passed to CombatSystem::damage()!");
        // roll evasion for the target

        if (percentileRoll(target_comp.value()->evasion)) {
            //evaded!
            std::cout << "But it evaded!\n";
            return;
        }

        // Create attacker damage range
        std::uniform_int_distribution dist(attacker_comp.value()->min_dmg, attacker_comp.value()->max_dmg);

        // Roll damage
        int dmg = dist(RNG::getInstance()->generator);
        std::cout << attacker << " Rolled damage: " << dmg << "!\n";

        // Use targets defense
        dmg = std::max(1, dmg - target_comp.value()->defense);
        std::cout << "Target def: " << target_comp.value()->defense << ", will take " << dmg << " damage.\n";

        // Will hit for dmg dmg. Reduce targets health...
        target_comp.value()->take_damage(dmg);
    }

    static void damageraw(entity_id_type &target, int dmg) {
        auto x = Registry::getInstance()->getComponentDataArray<CombatComponent>();
        auto target_comp = x->ifContainsGet(target);
        if (!target_comp.has_value())
            throw std::runtime_error("An invalid entity was passed to CombatSystem::damage()!");

        target_comp.value()->take_damage(dmg);
    }

    void removeEntity(entity_id_type &entid) override {
        reg->getComponentDataArray<CombatComponent>()->ifContainsRemove(entid);
    }

    void clear() override {
        reg->getComponentDataArray<CombatComponent>()->clear();
    }
};

