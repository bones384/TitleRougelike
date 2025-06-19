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
    std::cout<<"Combat system initialising!\n";

    if (instance == nullptr) instance = new CombatSystem(reg);

    std::cout << "Combat system initialised!\n";

}
void CombatSystem::update() {
    std::cout<<"Combat system updating - bring out yer dead!\n";
    for(auto &x : *reg->getComponentDataArray<CombatComponent>()) {
        if (!x->alive)
        {
            std::cout<<x->id<<" is no longer alive, executing func...\n";
            x->onDeath(x);
            // Remove entity!
            std::cout<<x->id<<" is about to be removed...\n";

            reg->removeEntity(x->id);

        }
    }
}
