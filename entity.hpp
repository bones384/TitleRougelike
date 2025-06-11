//
// Created by mkowa on 02.06.2025.
//

#pragma  once

#include <cstdint>
#include <functional>
#include "vector.hpp"

struct Entity {

    explicit operator std::uint16_t () const {
        return id;
    }

    using entity_id_type = typename std::uint16_t;

    entity_id_type id;
    bool active = false;
    bool discovered = false;
    std::function<void()> onDiscovered;
    sf::Vector2i position = {-1,-1};
    Entity *setDiscoveredFunction(std::function<void()> func);
    Entity *moveToTile(sf::Vector2i &where);
    Entity *putOnTile(sf::Vector2i &where);
    Entity(entity_id_type id) : id(id) {};

};

class Component
{
public:
    using entity_id_type = typename std::uint16_t;

    entity_id_type id;
    Component(entity_id_type &id) : id(id)
    {

    };
};