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

//std::shared_ptr<Registry::ComponentMatrix> Registry::GetComponentMatrix() {
  //  return regs;
//}


Registry::System::System(Registry *ptr) : reg(ptr) {

}
