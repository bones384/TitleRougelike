#include <iostream>
#include <ranges>
#include "ecs.hpp"
#include "level.hpp"
#include "actor.hpp"
#include "player.hpp"
#include "astar.hpp"
#include "coinflip.hpp"
#include "combat.hpp"
#include "enemy_types.hpp"
#include "LevelManager.hpp"
#include "save.hpp"
#include <filesystem>
#include <fstream>


constexpr int action_cost = 10;

void game_loop() {
    auto player = Player::getInstance();
    Level::getInstance()->computeFov(player->player_pos);//, [](coordTuple a) { return 0; });
    bool cont = true;
    while (cont) {
        for (auto &x: Registry::systems) {
            x->update();
        }

        // system("cls");

        auto level = Level::getInstance();
        for (int y = 0; y < level->height; y++) {
            for (int x = 0; x < level->width; x++) {
                auto tile = level->at({x, y});
                if (tile->discovered) {
                    if (tile->entities_on_tile.empty()) std::cout << level->at({x, y})->what;
                    else {
                        auto z = *tile->entities_on_tile.begin();
                        std::cout << (char) z->sprite;
                    }

                } else std::cout << " "; //<<Level::getInstance()->at({x, y})->visible
            }
            std::cout << '\n';
        }

        if (!Player::alive) {
            auto root = std::filesystem::current_path();
            auto savepath = root / ".." / "sv" / "sv.sav";
            std::filesystem::remove(savepath);
            // Player died! Game over!
            std::cout << "Player died! Game over! Press any key to return to menu.\n";
            std::cout << "Player score: " << player->score << " LVL: " << player->level << " XP: " << player->xp
                      << "\n";
            int x;
            std::cin >> x;
            return;
        }

        if (Player::getInstance()->isPlayerTurn) {

            char in;
            std::cin >> in;
            switch (in) {
                case 'w':
                    player->processMove({0, -1});
                    break;
                case 'a':
                    player->processMove({-1, 0});
                    break;
                case 's':
                    player->processMove({0, 1});
                    break;
                case 'd':
                    player->processMove({1, 0});
                    break;
                case 'q':
                    player->processMove({-1, -1});
                    break;
                case 'e':
                    player->processMove({1, -1});
                    break;
                case 'z':
                    player->processMove({-1, 1});
                    break;
                case 'c':
                    player->processMove({1, 1});
                    break;
                case 'x':
                    cont = false;
                    break;
                case 'm':
                    CombatSystem::damageraw(Player::player_id, 200);
                    break;
                default:
                    break;
            }
            player->isPlayerTurn = false;
            std::cout << "Player's turn has finished! \n";
            if (LevelManager::getInstance()->stage_complete) {
                LevelManager::getInstance()->next_stage();
                if (LevelManager::getInstance()->stage_complete and !player->alive) {
                    auto root = std::filesystem::current_path();
                    auto savepath = root / ".." / "sv" / "sv.sav";
                    std::filesystem::remove(savepath);

                    std::cout << "Game over - You reached the end of the dungeon!";
                    std::cout << "Player score: " << player->score << " LVL: " << player->level << " XP: " << player->xp
                              << "\n";
                    int x;
                    std::cin >> x;
                    return;
                }
            }
        }

        Level::getInstance()->computeFov(player->player_pos);//, [](coordTuple a) { return 0; });
    }
}

void start_game() {
    game_loop();
    // Cleanup before returning to menu
    Level::getInstance()->reset();
    Player::unload();
    Registry::clearEntities();
}

void prepare_game() {
    auto reg = Registry::getInstance();
    reg->AddSystem<ActorSystem>();
    reg->AddSystem<CombatSystem>();

    //Level::getInstance()->generate(27, 27);

    Player::init();
    auto player = Player::getInstance();
    auto lm = LevelManager::getInstance();
    lm->next_stage();
    player->score -= 1000;
    player->player_pos = Level::getInstance()->entrance;
    start_game();
}

void load_game() {
    Save loaded = Save::deserialize();
    std::mt19937 restored;
    std::stringstream sd;
    for (uint32_t val: loaded.SEED) {
        sd << val << " ";
    }
    sd >> restored;
    RNG::getInstance()->generator = restored;
    auto reg = Registry::getInstance();
    reg->AddSystem<ActorSystem>();
    reg->AddSystem<CombatSystem>();
    Player::init();

    auto player = Player::getInstance();
    auto lm = LevelManager::getInstance();

    auto player_combat = Registry::getInstance()->getComponentDataArray<CombatComponent>()->get(Player::player_id);


    player_combat->health = loaded.HP,
    player_combat->max_health = loaded.MAX_HP,
    player_combat->min_dmg = loaded.MIN_DMG,
    player_combat->max_dmg = loaded.MAX_DMG,
    player_combat->defense = loaded.DEFENSE,
    player_combat->evasion = loaded.EVASION,
    Player::xp = loaded.XP,
    player->level = loaded.LEVEL,
    lm->stage = loaded.SAVE_STAGE_NO,
    player->score = loaded.SCORE;

    lm->next_stage();
    start_game();
}

void show_leaderboards() {

}

void menu() {


    char in;
    bool save = false;
    while (true) {
        // Check if we have a saved game
    std::time_t tt;
    std::string ctimeStr;
        auto root = std::filesystem::current_path().parent_path();
        std::filesystem::create_directory(root / "sv");
        auto savepath = (root / "sv" / "sv.sav");
        if (std::filesystem::exists(savepath)) {
            save = true;
            auto sys_time = std::chrono::clock_cast<std::chrono::system_clock>(std::filesystem::last_write_time(savepath));
            tt = std::chrono::system_clock::to_time_t(sys_time);
            ctimeStr = std::ctime(&tt);
            ctimeStr.pop_back(); // remove trailing '\n'
        }
        std::cout << "T I T L E\n";
        std::cout << "Press x for new game, ";
        if(save) std::cout << "y to cont ("<<ctimeStr<< "), ";
        std::cout << "z to view leaderboards, a to exit.\n";

        std::cin >> in;
        switch (in) {
            case 'x':
                if(save)
                {
                    std::cout<<"Warning! Overriding save created on " << ctimeStr <<"! (y/n)\n";
                    char in2;
                    std::cin >> in2;
                    switch(in2)
                    {
                        case 'y':
                            prepare_game();
                            break;
                        case 'n':
                            break;
                    }
                }
                break;
            case 'y':
                if(save)
                load_game();
                break;
            case 'z':
                show_leaderboards();
                break;
            case 'a':
                return;
            default:
                break;

        }
    }
}

int main() {


    RNG::setSeed(123453);
    registerEnemies();
    menu();

    return 0;
}
