//
// Created by mkowa on 01.06.2025.
//

#pragma  once

#include <cstdint>
#include <utility>
#include <optional>
#include <queue>
#include <set>
#include "ecs.hpp"
#include "constants.hpp"

using energy_type = int;

class ActorComponent;

class ActorSystem : public Registry::System {
private:
    struct compare {
        bool operator()(const std::shared_ptr<ActorComponent> &lhs,
                        const std::shared_ptr<ActorComponent> &rhs) const;
    };

    std::multiset<std::shared_ptr<ActorComponent>, compare> temp;

    static ActorSystem *instance;

    ActorSystem() : System() {}

    ActorSystem(ActorSystem &other) = delete;

public:
    void nextTurn();

    void update() override;

    void wakeEntity(entity_id_type entid);

    void unwakeEntity(entity_id_type entid);

    void takeEnergy(entity_id_type entid, int n);

    void takeEnergy(entity_id_type entid);

    void removeEntity(entity_id_type &entid) override;

    static ActorSystem *getInstance();

    static void init(Registry *reg);

    void clear() override;
};


struct ActorComponent : public Component {
    energy_type energy_count = 0;
    energy_type energy_per_turn = 0;
    std::function<void(std::shared_ptr<ActorComponent>)> action;

    bool awake = false;

    void wakeup() {
        if (!awake) {
            awake = true;
            energy_count = 0;
            //? Could implement function on wake up, like spawning a '!'?
        }
    }

    void unwake() {
        if (awake) {
            awake = false;
            energy_count = 0;
        }
    }

    bool canAct() {
        return energy_count >= ACTION_COST;
    }

    void grantEnergy() {
        energy_count += energy_per_turn;
    }

    void takeEnergy() {
        energy_count -= ACTION_COST;
    }

    void takeEnergy(int n) {
        energy_count -= n;
    }

    ActorComponent(entity_id_type &ide, energy_type energy_per_turn = 5,
                   std::optional<std::function<void(std::shared_ptr<ActorComponent>)>> act = {}) : energy_per_turn(
            energy_per_turn), Component(ide) {
        if (act.has_value()) action = act.value();
        else
            action = [this](std::shared_ptr<ActorComponent> act) {
                std::cout << "I'm the actor for entity  " << act->id << " and i'm performing my action!\n";
            };
    }
};


