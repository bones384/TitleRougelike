//
// Created by mkowa on 20.06.2025.
//

#include "LevelManager.hpp"
#include "save.hpp"

LevelManager *LevelManager::instance = nullptr;

LevelManager *LevelManager::getInstance() {
    if (instance == nullptr) {
        instance = new LevelManager();
        instance->stage = 0;
    }
    return instance;
}

void LevelManager::next_stage() {
    auto level = Level::getInstance();
    for (auto &ent: Registry::getInstance()->entities) {
        if (ent->entity_type != entity_types::player) {
            Registry::getInstance()->removeEntity(ent->id);
        }
    }

    //Create and save new save
    auto player = Player::getInstance();

    auto player_combat = Registry::getInstance()->getComponentDataArray<CombatComponent>()->get(Player::player_id);
    std::stringstream sd;
    sd << RNG::getInstance()->generator;
    std::array<uint32_t, 625> state{0};
    for (size_t i = 0; i < 625; i++) {
        sd >> state[i];
    }
    Save save{
            .SEED = state,
            .HP = player_combat->health,
            .MAX_HP = player_combat->max_health,
            .MIN_DMG = player_combat->min_dmg,
            .MAX_DMG = player_combat->max_dmg,
            .DEFENSE = player_combat->defense,
            .EVASION = player_combat->evasion,
            .XP = player->xp,
            .LEVEL = player->level,
            .SAVE_STAGE_NO = stage,
            .SCORE = player->score
    };
    save.serialize();
    Save d = Save::load();
    Player::getInstance()->score += 1000;

    if (stage == stages.size()) {
        //Also game over!
        Player::getInstance()->alive = false;
        stage_complete = true;
        return;
    }
    level->reset();
    auto st = stages[stage];

    level->generate(st.dimensions.second, st.dimensions.first, getGenFromStage(st));
    Player::getInstance()->player_pos = level->entrance;
    Registry::entities.get(Player::player_id)->position=player->player_pos;
    stage++;
    stage_complete = false;
};

Generator getGenFromStage(Stage &s) {
    Generator g;
    g.numRoomTries = s.room_density,
    g.enemy_points = s.enemy_points,
    g.extraConnectorChance = s.extraConnectorChance,
    g.roomExtraSize = s.roomExtraSize,
    g.roomMinSize = s.roomMinSize,
    g.windingPercent = s.windingPercent,
    g.min_room_count = s.min_room_count;
    return g;
}

std::vector<Stage> LevelManager::stages{
        {
                .dimensions = {27, 27},
                .room_density = 600,
                .enemy_points = 10,
                .extraConnectorChance = 20,
                .roomExtraSize = 3,
                .roomMinSize = 2,
                .windingPercent = 20,
                .min_room_count = 3,
        },
        {
                .dimensions = {65, 35},
                .room_density = 800,
                .enemy_points = 25,
                .extraConnectorChance = 25,
                .roomExtraSize = 4,
                .roomMinSize = 3,
                .windingPercent = 35,
                .min_room_count = 7,
        },
};
