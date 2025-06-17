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



void doPlayerTurn() {
    static int i = 0;
    std::cout << "Turn " << i << "\n";
    std::cout << "Time for the players turn!\n";
    return;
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

    std::cout << "Player's turn has finished! \n";
    Player::getInstance()->isPlayerTurn = false;

}

int main() {

    Registry reg; // create reg holding 2 component types
    reg.AddSystem<ActorSystem>();
    auto entity = reg.AddEntity();
    Player::init(entity->id);
    auto player = Player::getInstance();

    reg.Add<ActorComponent>(player->player_id, 5, doPlayerTurn);
    ActorSystem::getInstance()->wakeEntity(entity->id);

    entity = reg.AddEntity();
    //   reg.Add(entity, DisplayComponent(1, 2, 'D'));
    //reg.Add(entity, ActorComponent(2, 3));
    reg.Add<ActorComponent>(entity, 10);
    int i = 0;
    ActorSystem::getInstance()->wakeEntity(entity->id);
    for(auto &x : reg.systems)
    {
        x->init();
        x->update();
    }
    ActorSystem::getInstance()->update();
    ActorSystem::getInstance()->update();
    ActorSystem::getInstance()->update();
    ActorSystem::getInstance()->update();
    ActorSystem::getInstance()->update();


/*
    struct test {
        int x;
        int y;
    };
    sparse_vector<test> actors;
    actors.push_back(0, {10, 1});
    actors.push_back(1, {5, 7});
    actors.push_back(2, {1, 5});
    actors.push_back(4, {2, 5});
    actors.push_back(5, {8, 5});
    actors.push_back(7, {11, 5});
    actors.push_back(6, {65, 5});



    auto sortfunc = [] (test a, test b) {
        return a.x>b.x;
    };

    actors.sort(sortfunc);

    actors.insertSorted(3,{9,2},sortfunc);
    for (auto &x: actors)
    {
        std::cout<<x.first.x<<","<<x.first.y<<'\n';
    }*/

/*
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

    auto temp = Level::getInstance()->at({1, 1});
    temp->what = '@';
    temp->blocks_light = false;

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

    */
    return 0;
}
