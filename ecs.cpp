//
// Created by mkowa on 02.06.2025.
//
#include "ecs.hpp"
#include "entity.hpp"

std::shared_ptr<Entity> Registry::AddEntity() {

    entity_id_type ent = entity_count++;
    auto entity = std::make_shared<Entity>(Entity(ent));
    entities.push_back(ent, std::forward<std::shared_ptr<Entity>>(entity));
    return entity;

}

Registry *Registry::getInstance() {
    if (instance == nullptr) {
        instance = new Registry();
    }
    return instance;
}

Registry *Registry::instance = nullptr;

Registry::System::System(Registry *ptr) : reg(ptr) {

}

std::vector<Registry::System *> Registry::systems;
sparse_vector<std::shared_ptr<Entity>> Registry::entities;
entity_id_type Registry::entity_count = 0;