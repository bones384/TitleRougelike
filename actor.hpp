//
// Created by mkowa on 01.06.2025.
//

#pragma  once

#include <cstdint>
#include <utility>
#include "ecs.hpp"

extern const int action_cost;

class ActorComponent;

//std::get<ComponentArray<TComponent>>(componentArrays)
class ActorSystem : public Registry::System {
private:
    static ActorSystem *instance;

    ActorSystem(Registry *ptr) : Registry::System(ptr) {}

    ActorSystem(ActorSystem &other) = delete;

public:
    void update() override;

    void wakeEntity(entity_id_type entid);

    void takeEnergy(entity_id_type entid, int n);

    void takeEnergy(entity_id_type entid);

    static ActorSystem *getInstance();

    static void init(Registry *reg);
};


struct ActorComponent : public Component {
    using energy_type = int;
    energy_type energy_count = 0;
    energy_type energy_per_turn = 5;
    std::function<void(entity_id_type &id)> action;

    bool awake = false;

    void wakeup() {
        if (!awake) {
            // std::cout << "Im actor for entity " << id << "and i've awoken!";
            awake = true;
            // function on wake up?}
        }
    }

    bool canAct() {
        return energy_count >= action_cost;
    }

    void grantEnergy() {
        energy_count += energy_per_turn;
    }

    void takeEnergy() {
        energy_count -= action_cost;
    }

    void takeEnergy(int n) {
        energy_count -= n;
    }

    ActorComponent(entity_id_type &ide, energy_type energy_per_turn,
                   std::function<void(entity_id_type &id)> act = [](entity_id_type &id) {
                       std::cout << "I'm the actor for entity  " << id << " and i'm performing my action!\n";
                       ActorSystem::getInstance()->takeEnergy(id);
                   }) : energy_per_turn(energy_per_turn), action(std::move(act)), Component(ide) {

    }
};

