//
// Created by mkowa on 02.06.2025.
//

#include "entity.hpp"
#include "level.hpp"
#include "vector.hpp"
Entity *Entity::moveToTile(coordTuple &where) {
    auto level =  Level::getInstance();
    if(position.x != -1)
    {
        level->at({position})->entities_on_tile.remove(id);
    }
    position=where;
    level->at({position})->entities_on_tile.push_back(id,this);
    return this;
}

Entity *Entity::setDiscoveredFunction(std::function<void()> func) {
        onDiscovered = (func);
        return this;
}

Entity *Entity::putOnTile(coordTuple where) {
    auto level =  Level::getInstance();
    position=where;
    level->at(position)->entities_on_tile.push_back(id,this);
    return this;
}


