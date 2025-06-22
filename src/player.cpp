//
// Created by mkowa on 20.06.2025.
//
#include "player.hpp"
#include "LevelManager.hpp"

std::shared_ptr<Entity> Player::player_entity;
std::shared_ptr<ActorComponent> Player::player_actor;
std::shared_ptr<CombatComponent> Player::player_combat;


void Player::init() {
    if (instance == nullptr) {
        auto reg = Registry::getInstance();
        instance = new Player;
        auto id = reg->AddEntity();
        player_entity = id;
        player_id = id->id;
        id->entity_type = entity_types::player;
        id->sprite_type = entity_sprites::player;
        reg->Add<ActorComponent>(Player::player_id, 5, doPlayerTurn);
        player_actor = reg->getComponentDataArray<ActorComponent>()->get(player_id);
        ActorSystem::getInstance()->wakeEntity(Player::player_id);
        reg->Add<CombatComponent>(player_id, 20, std::make_pair(3, 5), 2, 20, [](std::shared_ptr<CombatComponent> cm) {
            std::cout << "I'm the player and i've died...\n";
            alive = false;
            // cm->alive=true;

        });
        player_combat = reg->getComponentDataArray<CombatComponent>()->get(player_id);
        alive = true;
        xp = 0;
        //id->active?
    }
}

void Player::unload() {
    alive = true;
    delete instance;
    instance = nullptr;
}

bool Player::alive = true;
int Player::xp = 0;

entity_id_type Player::player_id = 0;
Player *Player::instance = nullptr;

Player *Player::getInstance() {
    if (instance == nullptr) {
        throw std::runtime_error("Attempting to get instance of non initialised player!");
    }
    return instance;
}

void Player::grantXP(int amt) {
    xp += amt;
    while (xp > level * 10) {
        levelUp();
    }
}

void Player::levelUp() {
    xp -= level * 10;
    auto cmb = Registry::getInstance()->getComponentDataArray<CombatComponent>()->get(player_id);
    cmb->max_health += 5;
    cmb->health = cmb->max_health;
    cmb->min_dmg += level / 2;
    cmb->max_dmg += level;
    cmb->evasion += 1;

}

void Player::processMove(coordTuple direction) {
    auto level = Level::getInstance();
    auto target_pos = player_pos + direction;
    // 1) is target out of bounds? If so, don't do anything
    if (level->outOfBounds(target_pos)) return;
    auto target_tile = (level->at(target_pos));
    // 2) is there an entity on the target tile?
    if (!target_tile->entities_on_tile.empty()) {
        // if so, what kind? if enemy, attack then try to move, if item, pick up, etc.
        auto target_entity = *target_tile->entities_on_tile.begin();
        if (target_entity->entity_type == entity_types::enemy) {
            CombatSystem::getInstance()->damage(player_id, target_entity->id);
        }
        isPlayerTurn = false;
        return;
    }
    // try to move into the tile (if you killed something you can takie it's place
    if (!target_tile->blocks_walking) {
        player_entity->moveToTile(target_pos);
        player_pos = target_pos;
        // Is it the exit? Update to ask for confirmation of descent
        if (target_tile->type == tile_types::stair_down) {
            // We're leaving! Reset ECS and Level to only contain the bare minimum,
            // generate new level, move player
            //TODO: Move to a custom "Next level" function, part of a level handler with different level types?
            LevelManager::getInstance()->stage_complete = true;
        }
        isPlayerTurn = false;
        return;
    }
}

void doPlayerTurn(std::shared_ptr<ActorComponent> act) {

    std::cout << "Time for the players turn!\n";

    Player::getInstance()->isPlayerTurn = true;

}
