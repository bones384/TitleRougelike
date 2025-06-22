//
// Created by mkowa on 20.06.2025.
//

#include "enemy.hpp"

std::unordered_map<std::string, EnemyBlueprint> EnemyFactory::map;

void EnemyFactory::registerType(const std::string &name, const EnemyBlueprint &blueprint) {
    map[name] = blueprint;
}

std::shared_ptr<Entity> EnemyFactory::spawn(const std::string &name, const coordTuple &pos) {
    auto &bp = map.at(name);
    auto reg = Registry::getInstance();
    auto entity = reg->AddEntity();

    reg->Add<ActorComponent>(entity, bp.energy_per_turn, bp.brain)->Add<CombatComponent>(entity, bp.max_health,
                                                                                         bp.damage, bp.defense,
                                                                                         bp.evasion, bp.onDeath);

    entity->entity_type = bp.type;
    entity->sprite_type = bp.sprite;
    entity->setDiscoveredFunction(bp.onDiscovered)->putOnTile(pos);

    return entity;
}

void basicEnemyBrain(std::shared_ptr<ActorComponent> act) {
    // 1. If next to player, attack the player
    auto playerpos = Player::getInstance()->player_pos;

    auto myentity = Registry::getInstance()->entities.get(act->id);
    auto mypos = myentity->position;

    auto route_to_player = astar_pathfind(mypos, playerpos);
    if (route_to_player.empty()) {
        // Uh oh.
        return;
    }
    if (route_to_player.size() == 1) {
        // Attack the player!
        auto systems = Registry::getInstance()->systems;
        auto cs = CombatSystem::getInstance();
        cs->damage(act->id, Player::player_id);
        return;
    }
    // 2. Else, move towards player

    auto nextpos = route_to_player.back();
    {
        //Move to nextpos
        myentity->moveToTile(nextpos);

    }
}
