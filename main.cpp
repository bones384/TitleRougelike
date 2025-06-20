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
#include <filesystem>
#include <fstream>


struct Save
{
    int SEED;
    int HP;
    int MAX_HP;
    int MIN_DMG;
    int MAX_DMG;
    int DEFENSE;
    int EVASION;
    int XP;
    int LEVEL;
    int SAVE_STAGE_NO;
    //  Function for Serialization
    void serialize()
    {
        auto root = std::filesystem::current_path();
        auto savepath = root / ".." /  "sv" /"sv.sav";
        std::ofstream file(savepath, std::ios::binary);
        if (!file.is_open()) {
            std::cerr
                    << "Error: Failed to open file for writing."
                    << std::endl;
            return;
        }
        file.write(reinterpret_cast<const char*>(this),
                   sizeof(*this));
        file.close();
        std::cout << "Object serialized successfully." << std::endl;
    }

    //  Function for Deserialization
    static Save deserialize()
    {
        auto root = std::filesystem::current_path();
        auto savepath = root / ".." / "sv" /"sv.sav";
        Save obj;
        std::ifstream file(savepath, std::ios::binary);
        if (!file.is_open()) {
            std::cerr
                    << "Error: Failed to open file for reading."
                    << std::endl;
            return obj;
        }
        file.read(reinterpret_cast<char*>(&obj),
                  sizeof(obj));
        file.close();
        std::cout << "Object deserialized successfully." << std::endl;
        return obj;
    }
};

constexpr int action_cost = 10;

void game_loop()
{
    auto player = Player::getInstance();
    Level::getInstance()->computeFov(player->player_pos);//, [](coordTuple a) { return 0; });
    bool cont = true;
    while (cont) {
        for (auto &x: Registry::systems) {x->update();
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
                        std::cout<<(char)z->sprite;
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
            if(LevelManager::getInstance()->stage_complete)
            {
                LevelManager::getInstance()->next_stage();
                if(LevelManager::getInstance()->stage_complete and !player->alive)
                {
                    std::cout<<"Game over - You reached the end of the dungeon!";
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
void start_game()
{
    game_loop();
    // Cleanup before returning to menu
    Level::getInstance()->reset();
    Player::unload();
    Registry::clearEntities();
}
void prepare_game()
{
    auto reg = Registry::getInstance();
    reg->AddSystem<ActorSystem>();
    reg->AddSystem<CombatSystem>();

    //Level::getInstance()->generate(27, 27);

    Player::init();
    auto player = Player::getInstance();
    auto lm = LevelManager::getInstance();
    lm->next_stage();
    player->score-=1000;
    player->player_pos = Level::getInstance()->entrance;
    start_game();
}
void load_game(std::string filename = "test")
{
start_game();
}
void show_leaderboards()
{

}
void menu()
{

    std::cout<<"T I T L E\n";
    std::cout<<"Press x for new game, y to cont, z to view leaderboards, a to exit.\n";
    char in;
    std::cin>>in;
    switch(in)
    {
        case 'x':
            prepare_game();
            break;
        case 'y':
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
int main() {

    Save s = {1,2,3,4,5,6,7,8,9,10};
    s.serialize();
    Save loaded = Save::deserialize();

    return 0;
    RNG::setSeed(123453);
    registerEnemies();
    menu();

    return 0;
}
