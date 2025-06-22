//
// Created by mkowa on 02.06.2025.
//

#pragma  once

#include <cstdint>
#include <functional>
#include "vector.hpp"
#include <memory>
#include "rendering.hpp"

enum class entity_types {
    none,
    enemy,
    player
};
enum class entity_sprites : int {
    none = 0,
    player = TEXTURE_PLAYER,
    tax_evasion = TEXTURE_TAX,
    carrot_druid = TEXTURE_CARROT,
    boxtopus = TEXTURE_BOX,
    samurai = TEXTURE_FISH,
    job_application = TEXTURE_JOB
};

struct Entity {

    explicit operator std::uint16_t() const {
        return id;
    }

    entity_sprites sprite_type = entity_sprites::none;
    using entity_id_type = typename std::uint16_t;
    std::shared_ptr<AtlasDrawable> sprite;
    entity_types entity_type = entity_types::none;
    entity_id_type id;
    bool active = false;
    bool discovered = false;
    std::function<void(entity_id_type id)> onDiscovered = [](entity_id_type id) { return; };
    coordTuple position = {-1, -1};

    Entity *setDiscoveredFunction(std::function<void(entity_id_type)> func);

    Entity *moveToTile(coordTuple &where);

    Entity *putOnTile(coordTuple where);

    Entity(entity_id_type id) : id(id) {};

    void updateSprite() {
        sprite = std::make_shared<AtlasDrawable>(AtlasDrawable((int) sprite_type));
    }

};

class Component {
public:
    using entity_id_type = typename std::uint16_t;

    entity_id_type id;

    Component(entity_id_type &id) : id(id) {

    };
};