#include <iostream>
#include <utility>
#include <vector>
#include <cstdint>
#include <array>
#include <complex>
#include <set>
#include <functional>
#include <memory>
#include <ranges>
#include "sparse.hpp"
#include "ecs.hpp"
#include "level.hpp"
#include "actor.hpp"
#include "player.hpp"
#include "astar.hpp"
#include "coinflip.hpp"
#include "combat.hpp"
#include "enemy.hpp"
#include "enemy_types.hpp"

constexpr int action_cost = 10;


int main() {
    //RNG::setSeed(12345);
    auto reg = Registry::getInstance();
    registerEnemies();
    reg->AddSystem<ActorSystem>();
    reg->AddSystem<CombatSystem>();
    Level::getInstance()->generate(27, 27);


    Player::init();

    Level::getInstance()->reset();
    Player::unload();
    Registry::clearEntities();
    Level::getInstance()->generate(27, 27);
    Player::init();
    auto player = Player::getInstance();

    auto entity = EnemyFactory::spawn("tax_evasion", Level::getInstance()->entrance + coordTuple(1, 1));
    ActorSystem::getInstance()->wakeEntity(entity->id);


    player->player_pos = Level::getInstance()->entrance;


    Level::getInstance()->computeFov(player->player_pos, [](coordTuple a) { return 0; });
    bool cont = true;
    while (cont) {
        for (auto &x: Registry::systems) {
            x->update();
        }

        system("cls");

        auto level = Level::getInstance();
        for (int y = 0; y < level->height; y++) {
            for (int x = 0; x < level->width; x++) {
                auto tile = level->at({x, y});
                if (tile->visible) {
                    if (tile->entities_on_tile.empty()) std::cout << level->at({x, y})->what;
                    else {
                        auto z = *tile->entities_on_tile.begin();
                        if (z->sprite == entity_sprites::tax_evasion) std::cout << 'o';
                        else if (z->sprite == entity_sprites::player) std::cout << '@';
                    }

                } else std::cout << " "; //<<Level::getInstance()->at({x, y})->visible
            }
            std::cout << '\n';
        }

        if (!Player::alive) {
            // Player died! Game over!
            std::cout << "Player died! Game over! Press any key to return to menu.\n";
            std::cout << "Player score: " << player->score << " LVL: " << player->level << " XP: " << player->xp
                      << "\n";
            int x;
            std::cin >> x;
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
        }

        Level::getInstance()->computeFov(player->player_pos, [](coordTuple a) { return 0; });
    }

    Level::getInstance()->reset();
    return 0;
}
