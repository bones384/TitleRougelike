//
// Created by mkowa on 03.06.2025.
//
#include <thread>
#include "actor.hpp"

void ActorSystem::update() {
    std::cout << "Actor system updating!\n";
    auto &a = reg->GetComponentDataArray<ActorComponent>();
    for (auto &x: a) {
        std::cout << "Actor system: " << x.second << "!\n";

        // ...
        auto &actor_c = x.first;
        auto this_entity = reg->entities.get(x.second);

        if (actor_c.awake) {
            // std::cout << "Entity is awake! Granting energy!\n";
            actor_c.grantEnergy();
            // std::cout << "Checking if entity has enough energy to action...\n";
            if (actor_c.canAct()) {
                //  std::cout << "Yup! " << actor_c.energy_count << " Acting...\n";
                actor_c.action(x.second);
            } else {
                // std::cout << "Nope! " << actor_c.energy_count << " Skipping...\n";
            }
        } else {
            //   std::cout << "Entity is not awake, skipping..." << '\n';
        }
        //std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }
}

void ActorSystem::takeEnergy(entity_id_type entid) {
    auto ent = reg->GetComponentDataArray<ActorComponent>().ifContainsGet(entid);
    if (ent != nullptr) ent->takeEnergy();
}

void ActorSystem::takeEnergy(entity_id_type entid, int n) {
    auto ent = reg->GetComponentDataArray<ActorComponent>().ifContainsGet(entid);
    if (ent != nullptr) ent->takeEnergy(n);
}

void ActorSystem::wakeEntity(entity_id_type entid) {
    //std::cout << "Waking entity " << entid << "\n";
    auto ent = reg->GetComponentDataArray<ActorComponent>().ifContainsGet(entid);
    if (ent != nullptr) ent->wakeup();
    else throw 123;
}

ActorSystem *ActorSystem::instance = nullptr;

ActorSystem *ActorSystem::getInstance() {
    if (instance != nullptr) return instance;
    else throw std::runtime_error("Attemting to get instance of noninitialised actor system!");
}

void ActorSystem::init(Registry *reg) {
    std::cout << "Actor system initialised!\n";
    if (instance == nullptr) instance = new ActorSystem(reg);
}

