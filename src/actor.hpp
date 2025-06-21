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


// Always insert-sorted actors!

extern const int ACTION_COST;

class ActorComponent;

bool sortbyenergy(const ActorComponent &a, const ActorComponent &b);

//std::get<ComponentArray<TComponent>>(componentArrays)
class ActorSystem : public Registry::System {
private:
    struct compare {
        bool operator()(const std::shared_ptr<ActorComponent> &lhs,
                        const std::shared_ptr<ActorComponent> &rhs) const;
    };

    std::multiset<std::shared_ptr<ActorComponent>, compare> temp;

    static ActorSystem *instance;

    ActorSystem(Registry *ptr) : Registry::System(ptr) {}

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
    energy_type energy_per_turn;
    std::function<void(std::shared_ptr<ActorComponent>)> action;

    bool awake = false;

    void wakeup() {
        if (!awake) {
            // std::cout << "Im actor for entity " << id << "and i've awoken!";
            awake = true;
            energy_count = 0;
            // function on wake up?}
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


template<>
void Registry::Add<ActorComponent>(entity_id_type &entityId, energy_type energy_per_turn,
                                   std::optional<std::function<void(entity_id_type &id)>> act);