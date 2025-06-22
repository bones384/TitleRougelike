//
// Created by mkowa on 19.06.2025.
//

#include "combat.hpp"

CombatSystem *CombatSystem::instance = nullptr;

CombatSystem *CombatSystem::getInstance() {
    if (instance != nullptr) return instance;
    else throw std::runtime_error("Attemting to get instance of noninitialised Combat system!");
}

void CombatSystem::init(Registry *reg) {
    //std::cout << "Combat system initialising!\n";

    if (instance == nullptr) instance = new CombatSystem();

    // std::cout << "Combat system initialised!\n";

}

void CombatSystem::update() {
    //std::cout << "Combat system updating - bring out yer dead!\n";
    auto reg_cpy = *Registry::getInstance()->getComponentDataArray<CombatComponent>();
    for (auto x: reg_cpy) {
        if (!x->alive) {
            // std::cout << x->id << " is no longer alive, executing func...\n";
            x->onDeath(x);
            if (Registry::getInstance()->entities[x->id]->entity_type == entity_types::player) continue;
            // Remove entity!
            // std::cout << x->id << " is about to be removed...\n";

            Registry::getInstance()->removeEntity(x->id);

        }
    }
}
