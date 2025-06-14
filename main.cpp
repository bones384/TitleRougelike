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
/*
 * TODO:
 * Fix drunk pathfinding
 * Get enemy ai and combat working
 * player stats, level progression
 * saving
 * graphics
 * menu, settings
 */
constexpr int action_cost = 10;


void doPlayerTurn(entity_id_type &id) {
    static int i = 0;
    std::cout << "Turn " << i << "\n";
    std::cout << "Time for the players turn!\n";

    auto player = Player::getInstance();
    Player::getInstance()->isPlayerTurn = true;
    char in;
    std::cin >> in;
    switch (in) {
        case 'w':
            player->move({0, -1});
            break;
        case 'a':
            player->move({-1, 0});
            break;
        case 's':
            player->move({0, 1});
            break;
        case 'd':
            player->move({1, 0});
            break;
        case 'x':
            break;
        default:
            break;
    }
    ActorSystem::getInstance()->takeEnergy(id);

    std::cout << "Player's turn has finished! \n";
    Player::getInstance()->isPlayerTurn = false;

}

int main() {


    Registry reg; // create reg holding 2 component types
    reg.AddSystem<ActorSystem>();
    //RNG::setSeed();
    RNG::setSeed(std::chrono::high_resolution_clock::now().time_since_epoch().count());
    auto entity = reg.AddEntity();
    Player::init(entity->id);
    auto player = Player::getInstance();
    // reg.Add(entity, DisplayComponent(1, 1, 'A'));
    //reg.Add(entity, ActorComponent(1, 1));
    reg.Add<ActorComponent>(player->player_id, 5, doPlayerTurn);
    ActorSystem::getInstance()->wakeEntity(entity->id);

    entity = reg.AddEntity();
    //   reg.Add(entity, DisplayComponent(1, 2, 'D'));
    //reg.Add(entity, ActorComponent(2, 3));
    reg.Add<ActorComponent>(entity, 10);
    int i = 0;
    ActorSystem::getInstance()->wakeEntity(entity->id);

    Level::getInstance()->generate(65, 35);


    player->player_pos = {1, 1};
   /* for (int y = 0; y < Level::getInstance()->height; y++) {
        for (int x = 0; x < Level::getInstance()->width; x++)
            std::cout << Level::getInstance()->at({x, y})->position.x << ","
                      << Level::getInstance()->at({x, y})->position.y << " ";
        std::cout << '\n';
    }*/
    auto temp = Level::getInstance()->at({1, 1});
    temp->what = '@';
    temp->blocks_light = false;



   /* Level::getInstance()->at({5, 7})->what = '#';


    Level::getInstance()->at({5, 7})->blocks_light = true;
    Level::getInstance()->at({5, 7})->blocks_walking = true;

    Level::getInstance()->at({5, 3})->what = '#';
    Level::getInstance()->at({5, 3})->blocks_light = true;
    Level::getInstance()->at({5, 3})->blocks_walking = true;


    Level::getInstance()->at({5, 4})->blocks_walking = true;
    Level::getInstance()->at({5, 4})->blocks_light = true;
    Level::getInstance()->at({5, 4})->what = '#';

    Level::getInstance()->at({5, 6})->blocks_light = true;
    Level::getInstance()->at({5, 6})->blocks_walking = true;
    Level::getInstance()->at({5, 6})->what = '#';


    for (int i = 0; i < 10; i++) {
        Level::getInstance()->at({i, 0})->blocks_light = true;
        Level::getInstance()->at({i, 0})->blocks_walking = true;
        Level::getInstance()->at({i, 0})->what = '#';

        Level::getInstance()->at({i, 9})->blocks_light = true;
        Level::getInstance()->at({i, 9})->blocks_walking = true;
        Level::getInstance()->at({i, 9})->what = '#';

        Level::getInstance()->at({0, i})->blocks_light = true;
        Level::getInstance()->at({0, i})->blocks_walking = true;
        Level::getInstance()->at({0, i})->what = '#';

        Level::getInstance()->at({9, i})->blocks_light = true;
        Level::getInstance()->at({9, i})->blocks_walking = true;
        Level::getInstance()->at({9, i})->what = '#';
    }*/
    Level::getInstance()->computeFov(player->player_pos, [] (coordTuple a) {return 0;});
    char in;
    bool cont = true;
    route backup;

    while (cont) {
        for (auto &x: reg.systems) {
            x->update();
        }

        i++;
        system("cls");

        while(!backup.empty())
        {
            // std::cout<<path.back().x<<","<<path.back().y<<'\n';
            if(backup.back()!=player->player_pos) Level::getInstance()->at({backup.back()})->what='.';
            backup.pop_back();
        }
        route path = astar_pathfind(coordTuple{1,1},player->player_pos);
        backup = path;
        while(!path.empty())
        {
             std::cout<<path.back().x<<","<<path.back().y<<'\n';
            Level::getInstance()->at({1, 1})->what = '*';

            if(path.back()!=player->player_pos) Level::getInstance()->at({path.back()})->what='*';
            path.pop_back();
        }


        for (int y = 0; y < Level::getInstance()->height; y++) {
            for (int x = 0; x < Level::getInstance()->width; x++) {
                if (Level::getInstance()->at({x, y})->visible)
                    std::cout << Level::getInstance()->at({x, y})->what;
                else std::cout << " "; //<<Level::getInstance()->at({x, y})->visible
            }
            std::cout << '\n';
        }





        Level::getInstance()->computeFov(player->player_pos);//, [] (coordTuple a) {return 0;});
    }

    Level::getInstance()->reset();


    return 0;
}
