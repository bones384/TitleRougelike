//
// Created by mkowa on 02.06.2025.
//

#pragma  once

#include <cstdint>
#include <functional>
#include "vector.hpp"

enum class entity_types {
    none,
    enemy,
    player
};
enum class entity_sprites {
    none,
    player,
    tax_evasion
};

struct Entity {

    explicit operator std::uint16_t() const {
        return id;
    }

    entity_sprites sprite = entity_sprites::none;
    using entity_id_type = typename std::uint16_t;

    entity_types entity_type = entity_types::none;
    entity_id_type id;
    bool active = false;
    bool discovered = false;
    std::function<void()> onDiscovered = []() { return; };
    coordTuple position = {-1, -1};

    Entity *setDiscoveredFunction(std::function<void()> func);

    Entity *moveToTile(coordTuple &where);

    Entity *putOnTile(coordTuple where);

    Entity(entity_id_type id) : id(id) {};

};

class Component {
public:
    using entity_id_type = typename std::uint16_t;

    entity_id_type id;

    Component(entity_id_type &id) : id(id) {

    };
};