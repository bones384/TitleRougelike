//
// Created by mkowa on 03.06.2025.
//
#include <thread>
#include "actor.hpp"


void ActorSystem::update() {
    std::cout << "Actor system updating!\n";
    // Get entity with the most energy
    if (temp.empty()) {
        std::cout << "No entities in buffer - new turn time!\n";
        nextTurn();
        return;
    }

    auto it = temp.begin();
    auto ptr = *it;
    std::cout << "Entity with most energy: " << ptr->id << "(" << ptr->energy_count << ")" << "\n";

    while (true) {
        std::cout << "Evaluating entity: " << ptr->id << "(" << ptr->energy_count << ")" << "\n";

        // If it can act...
        if (ptr->canAct()) {
            std::cout << "It can act!\n";

            // Act!
            ptr->action(ptr);
            // Take energy!
            ptr->takeEnergy();
            if (!ptr->canAct()) {
                std::cout << "It can't act again, removing from buffer!\n";

                temp.erase(it);
            } else {
                std::cout << "It can act again, removing from buffer and reinserting!\n";

                auto ext = temp.extract(ptr);
                temp.erase(ptr);
                temp.insert(ext.value());
            }
            std::cout << "Updated an entity - exiting back to main!\n";
            break; // Finished updating, exit back to main
        }
        //It can't act, lets check more...
        it++;
        if (it == temp.end()) {
            std::cout << "No more entities can act - new turn time!";
            nextTurn();
            break;
        }
        ptr = *it;
    }
    // TODO: Broadcast a new turn message?

}

void ActorSystem::takeEnergy(entity_id_type entid) {
    auto ent = reg->getComponentDataArray<ActorComponent>()->ifContainsGet(entid);
    if (ent.has_value()) ent.value()->takeEnergy();
}

void ActorSystem::takeEnergy(entity_id_type entid, int n) {
    auto ent = reg->getComponentDataArray<ActorComponent>()->ifContainsGet(entid);
    if (ent.has_value()) ent.value()->takeEnergy(n);
}

void ActorSystem::wakeEntity(entity_id_type entid) {
    //std::cout << "Waking entity " << entid << "\n";
    auto ent = reg->getComponentDataArray<ActorComponent>()->ifContainsGet(entid);
    if (ent.has_value()) ent.value()->wakeup();
}

void ActorSystem::unwakeEntity(entity_id_type entid) {
    //std::cout << "unwaking entity " << entid << "\n";
    auto ent = reg->getComponentDataArray<ActorComponent>()->ifContainsGet(entid);
    if (ent.has_value()) ent.value()->unwake();
}

ActorSystem *ActorSystem::instance = nullptr;

ActorSystem *ActorSystem::getInstance() {
    if (instance != nullptr) return instance;
    else throw std::runtime_error("Attemting to get instance of noninitialised actor system!");
}

void ActorSystem::init(Registry *reg) {
    std::cout << "Actor system initialising!\n";

    if (instance == nullptr) instance = new ActorSystem(reg);

    std::cout << "Actor system initialised!\n";

}

void ActorSystem::nextTurn() {
    std::cout << "A new turn is happening!\n";
    temp.clear();
    for (auto &x: *reg->getComponentDataArray<ActorComponent>()) {
        std::cout << "Checking component for entity " << x->id << "\n";

        if (x->awake) {
            std::cout << "Its awake, granting energy and inserting it into temp!\n";

            x->grantEnergy();
            temp.insert(x);
        }

    }
}

void ActorSystem::removeEntity(entity_id_type &entid) {
    auto x = reg->getComponentDataArray<ActorComponent>()->ifContainsGet(entid);
    if(x.has_value()) temp.erase(x.value());
    reg->getComponentDataArray<ActorComponent>()->ifContainsRemove(entid);
}

void ActorSystem::clear() {
    reg->getComponentDataArray<ActorComponent>()->clear();
    temp.clear();
}

bool sortbyenergy(const ActorComponent &a, const ActorComponent &b) {
    if (!a.awake and b.awake) return true;
    return a.energy_count < b.energy_count;
}
// TODO: SORT REGISTRY BASED ON AWAKEDNESS
/*
template<>
void Registry::Add<ActorComponent>(entity_id_type &entityId, energy_type energy_per_turn,
                                   std::optional<std::function<void(entity_id_type &id)>> act) {

    sparse_vector<ActorComponent> &a = getComponentDataArray<ActorComponent>();

    if(act.has_value()) a.insertSorted(entityId, std::forward<ActorComponent>(ActorComponent(entityId, energy_per_turn,act.value())),sortbyenergy);
    else a.insertSorted(entityId, std::forward<ActorComponent>(ActorComponent(entityId, energy_per_turn,act.value())),sortbyenergy);
}
*/
bool ActorSystem::compare::operator()(const std::shared_ptr<ActorComponent> &lhs,
                                      const std::shared_ptr<ActorComponent> &rhs) const {
    return lhs->energy_count > rhs->energy_count;
}
