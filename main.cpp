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

constexpr int action_cost = 10;



void doPlayerTurn(std::shared_ptr<ActorComponent> act) {

    static int i = 0;
    std::cout << "Turn " << i << "\n";
    std::cout << "Time for the players turn!\n";

    auto player = Player::getInstance();
    Player::getInstance()->isPlayerTurn = true;

}
void basicEnemyBrain(ActorComponent &act)
{
    // 1. If next to player, attack the player
    auto playerpos = Player::getInstance()->player_pos;
    auto mypos = ;
    // 2. Else, move towards player
    // Thats it lol
}
int main() {


    Registry reg; // create reg holding 2 component types
    reg.AddSystem<ActorSystem>();
    reg.AddSystem<CombatSystem>();
    auto attacker = reg.AddEntity();
    auto attackee = reg.AddEntity();

    reg.Add<ActorComponent>(attacker,5, [&attacker, &attackee] (std::shared_ptr<ActorComponent> actor) {
        std::cout<<"Attacker "<<actor->id<<"attacking!\n";
        CombatSystem::getInstance()->damage(attacker->id,attackee->id);
    });

    reg.Add<ActorComponent>(attackee,10, [&attacker, &attackee] (std::shared_ptr<ActorComponent> actor) {
        std::cout<<"Attackee "<<actor->id<<"Attacking!\n";
        CombatSystem::getInstance()->damage(attackee->id,attacker->id);
    });

    reg.Add<CombatComponent>(attacker,20,std::make_pair(3,5),2,20,[] (std::shared_ptr<CombatComponent> cm) {
        std::cout<<"I'm the attacker and i've died... fuck\n";
    });
    reg.Add<CombatComponent>(attackee,15,std::make_pair(1,2),0,15,[&attacker] (std::shared_ptr<CombatComponent> cm) {
        std::cout<<"I'm the attackee and i've died... but i'm taking the attacker with me!\n";
        CombatSystem::getInstance()->damageraw(attacker->id,69);
    });

    ActorSystem::getInstance()->wakeEntity(attacker->id);
    ActorSystem::getInstance()->wakeEntity(attackee->id);

char in;
    while(reg.entities.contains(attackee->id))
    {

        for(auto &x : reg.systems)
        {
            x->update();
           // std::cin>>in;
        }
    }


    return 0;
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

    Level::getInstance()->generate(27, 27);


    player->player_pos = Level::getInstance()->entrance;

    auto temp = Level::getInstance()->at({1, 1});
    temp->what = '@';
    temp->blocks_light = false;

    Level::getInstance()->computeFov(player->player_pos, [] (coordTuple a) {return 0;});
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
        route path = astar_pathfind(Level::getInstance()->exit,player->player_pos);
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


        if(Player::getInstance()->isPlayerTurn) {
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
                default:
                    break;
            }
            player->isPlayerTurn=false;
            std::cout << "Player's turn has finished! \n";
        }


        Level::getInstance()->computeFov(player->player_pos, [] (coordTuple a) {return 0;});



    }

    Level::getInstance()->reset();

    return 0;
}
