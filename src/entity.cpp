//
// Created by mkowa on 02.06.2025.
//

#include "entity.hpp"

#include <utility>
#include "level.hpp"
#include "vector.hpp"
#include "ecs.hpp"

Entity *Entity::moveToTile(coordTuple &where) {
    auto level = Level::getInstance();
    if (position.x != -1) {
        level->at({position})->entities_on_tile.remove(id);
        level->at(position)->blocks_walking = false;

    }
    position = where;
    level->at({position})->entities_on_tile.push_back(id, std::shared_ptr<Entity>(
            Registry::entities.get(id)));
    level->at(position)->blocks_walking = true;

    return this;
}

Entity *Entity::setDiscoveredFunction(std::function<void(entity_id_type)> func) {
    onDiscovered = (func);
    return this;
}

Entity *Entity::putOnTile(coordTuple where) {
    auto level = Level::getInstance();
    position = where;
    level->at(position)->blocks_walking = true;
    level->at(position)->entities_on_tile.push_back(id,
                                                    std::shared_ptr<Entity>(Registry::getInstance()->entities.get(id)));
    return this;

}


