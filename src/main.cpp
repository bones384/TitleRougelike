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
#include "rendering.hpp"
#include "TGUI/TGUI.hpp"
#include "TGUI/Backend/SFML-Graphics.hpp"

void updatesprites()
{
    auto grid = Grid::getInstance();
    auto level = Level::getInstance();
    for (int y = 0; y < level->height; y++) {
        for (int x = 0; x < level->width; x++) {
            auto tile = level->at({x, y});

            tile->update();
            tile->sprite->sprite.setPosition(grid->getPos(x,y));
        }
    }
    for(auto &ent : Registry::getInstance()->entities)
    {
        ent->updateSprite();
    }
}

void game_loop(sf::RenderWindow &window) {

    std::vector<Layer> layers;
    layers.reserve(LAYER_COUNT);
    for (int i = 0; i < LAYER_COUNT; i++) {
        layers.emplace_back();
    }
    auto grid = Grid::getInstance();
    auto player = Player::getInstance();
    PlayerSprite playerSprite(player->player_pos,TEXTURE_PLAYER);

    sf::RenderTexture render_texture({RENDER_TEXTURE_SIZE, RENDER_TEXTURE_SIZE});
    sf::Sprite ss(render_texture.getTexture());
    ss.setOrigin({500, 500});
    ss.move({250, 250});
    sf::View viewt1 = render_texture.getView();
    viewt1.zoom(INITIAL_ZOOM_FACTOR);
    viewt1.setCenter(grid->getPos(playerSprite.getPos())+sf::Vector2f{0.5f*ATLAS_TEXTURE_RESOLUTION,0.5f*ATLAS_TEXTURE_RESOLUTION});
    render_texture.setView(viewt1);

    bool moved = false;
    bool new_generated = true;
    layers[ENTITY_LAYER].addDrawableToLayer(&playerSprite);
    Level::getInstance()->computeFov(player->player_pos);//, [](coordTuple a) { return 0; });
    bool cont = true;

    AnimatedDrawable at(TEXTURE_SCONCE,4);
    at.sprite.setPosition({50,50});

    int tacc = 0;
    bool doturn = true;

    while (cont and window.isOpen()) {

        if(new_generated) updatesprites();


        auto deltat = TextureAtlas::frameClock.restart();
        auto deltatm =  deltat.asMilliseconds();
       auto deltats =  deltat.asSeconds();
       tacc=tacc+deltatm;
       if(tacc>MILLISECONDS_PER_TURN)
       {
           tacc-=MILLISECONDS_PER_TURN;
           doturn=true;
       }
        float delta = 0;

        {if(!player->isPlayerTurn && doturn)
            for (auto &x: Registry::systems) {
                x->update();
            }
        }
    doturn=false;
        while (auto event = window.pollEvent()) {

            if (event->is<sf::Event::Closed>())
                window.close();
            if (const auto *mouseWheelScrolled = event->getIf<sf::Event::MouseWheelScrolled>()) {
                delta = mouseWheelScrolled->delta;
            }
        }
        sf::Vector2f deltam = {0, 0};

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
            deltam.x = -1;
        } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
            deltam.x = 1;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) {
            deltam.y = 1;
        } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) {
            deltam.y = -1;
        }
        if (deltam.x != 0 or deltam.y != 0) {
            deltam = deltam.normalized();
            deltam.x *= PAN_SPEED * deltats;
            deltam.y *= PAN_SPEED * deltats;
        }

        TextureAtlas::shader.setUniform("iResolution", sf::Vector2f(window.getSize()));
        TextureAtlas::shader.setUniform("iTime", TextureAtlas::programClock.getElapsedTime().asSeconds());
        TextureAtlas::shader.setUniform("doCurve", 1);
        window.clear();

        playerSprite.moveTo(player->player_pos);
        sf::View viewt = render_texture.getView();
        if ( viewt.getSize().x/render_texture.getSize().x < 0.1) delta = std::min(0.f, delta);
        if ( viewt.getSize().x/render_texture.getSize().x > 1) delta = std::max(0.f, delta);
        auto factor = 1 + (-delta / 10);
        viewt.zoom(factor);
        viewt.move(deltam);
        if(moved) viewt.setCenter(grid->getPos(playerSprite.getPos())+sf::Vector2f{0.5f*ATLAS_TEXTURE_RESOLUTION,0.5f*ATLAS_TEXTURE_RESOLUTION});
        moved = false;
        render_texture.setView(viewt);
        render_texture.clear(sf::Color::Black);


        auto level = Level::getInstance();
        for (int y = 0; y < level->height; y++) {
            for (int x = 0; x < level->width; x++) {
                auto tile = level->at({x, y});
                if (tile->discovered) {
                    (tile->sprite)->draw(render_texture);
                }
                if(tile->visible)
                {
                    for(auto x : tile->entities_on_tile)
                    {
                        x->sprite->sprite.setPosition(grid->getPos(tile->position));
                        x->sprite->draw(render_texture);
                    }
                }
            }
        }

        layers[STATIC_LAYER].draw(render_texture);
        layers[ENTITY_LAYER].draw(render_texture);
        render_texture.display();

        window.draw(ss, &TextureAtlas::shader);
        at.draw(window);
        window.display();

        if (!Player::alive) {
            auto root = std::filesystem::current_path();
            auto savepath = root / ".." / "sv" / "sv.sav";
            std::filesystem::remove(savepath);
            // Player died! Game over!
            std::cout << "Player died! Game over! Press any key to return to menu.\n";
            std::cout << "Player score: " << player->score << " LVL: " << player->level << " XP: " << player->xp
                      << "\n";
            tgui::Gui gui(window);
            auto box = tgui::MessageBox::create();
            gui.add(box);
            box->setPosition("50%","50%");
            box->setOrigin(0.5,0);
            box->setText("Player score: " + std::to_string(player->score) +
            " LVL: " + std::to_string(player->level) + " XP: " + std::to_string(player->xp));
            box->setTitle("Game Over!");
            box->addButton("Return to menu");
            bool loop = true;
            box->onButtonPress([msgBox=box.get(),&loop](const tgui::String& button){


                loop = false;
            });
            while(loop)
            {
                box->setVisible(true);
                while (auto event = window.pollEvent()) {
                    gui.handleEvent(*event);
                    if (event->is<sf::Event::Closed>())
                        window.close();
                }
                window.clear();

                window.draw(ss,&TextureAtlas::shader);
                gui.draw();

                window.display();
            }
            return;
        }

        if (Player::getInstance()->isPlayerTurn) {
            doturn=false;
            player->isPlayerTurn = false;

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
                player->processMove({0, -1});
            else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
                player->processMove({-1, 0});
            else
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
                player->processMove({0, 1});
            else
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
                player->processMove({1, 0});
            else
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Q))
                player->processMove({-1, -1});
            else
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::E))
                player->processMove({1, -1});
            else
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Z))
                player->processMove({-1, 1});
            else
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::C))
                player->processMove({1, 1});
            else
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::X))
                cont = false;
            else
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::M))
                CombatSystem::damageraw(Player::player_id, 200);
            else         player->isPlayerTurn = true;
            if(!player->isPlayerTurn)
            {
                std::cout << "Player's turn has finished! \n";

                moved=true;
                doturn=true;
            }
        if (LevelManager::getInstance()->stage_complete) {
            LevelManager::getInstance()->next_stage();
            new_generated=true;
            if (LevelManager::getInstance()->stage_complete and !player->alive) {
                auto root = std::filesystem::current_path();
                auto savepath = root / ".." / "sv" / "sv.sav";
                std::filesystem::remove(savepath);

                std::cout << "Game over - You reached the end of the dungeon!";
                std::cout << "Player score: " << player->score << " LVL: " << player->level << " XP: " << player->xp
                          << "\n";
                tgui::Gui gui(window);
                auto box = tgui::MessageBox::create();
                gui.add(box);
                box->setPosition("50%","50%");
                box->setOrigin(0.5,0);
                box->setText("You reached the end of the dungeon! Player score: " + std::to_string(player->score) +
                             " LVL: " + std::to_string(player->level) + " XP: " + std::to_string(player->xp));
                box->setTitle("Game Over!");
                box->addButton("Return to menu");
                bool loop = true;
                box->onButtonPress([msgBox=box.get(),&loop](const tgui::String& button){


                    loop = false;
                });
                while(loop)
                {
                    box->setVisible(true);
                    while (auto event = window.pollEvent()) {
                        gui.handleEvent(*event);
                        if (event->is<sf::Event::Closed>())
                            window.close();
                    }
                    window.clear();

                    window.draw(ss,&TextureAtlas::shader);
                    gui.draw();

                    window.display();
                }
                return;
            }
        }

    }
    Level::getInstance()->computeFov(player->player_pos);//, [](coordTuple a) { return 0; });
}

}

void start_game(sf::RenderWindow &window) {
    game_loop(window);
    // Cleanup before returning to menu
    Level::getInstance()->reset();
    Player::unload();
    Registry::clearEntities();
}

void prepare_game(sf::RenderWindow &window) {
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
    start_game(window);
}

void load_game(sf::RenderWindow &window) {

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
    start_game(window);
}

void show_leaderboards() {

}

void menu(sf::RenderWindow &window) {
    bool checksave = true;
    bool save = false;

    RNG::setSeed(std::chrono::system_clock::now().time_since_epoch().count());
    // Check if we have a saved game
    std::time_t tt;
    std::string ctimeStr;


    sf::RenderTexture uitexture({500, 500});
    tgui::Gui gui(uitexture);

    tgui::Label::Ptr title = tgui::Label::create();
    tgui::Button::Ptr startbutton = tgui::Button::create();
    tgui::Button::Ptr continuebutton = tgui::Button::create();
    tgui::Button::Ptr exitbutton = tgui::Button::create();
    tgui::Button::Ptr leaderbutton = tgui::Button::create();

    auto main_menu_group = tgui::Group::create();
    gui.add(main_menu_group);
    main_menu_group->add(title);
    main_menu_group->add(startbutton);
    main_menu_group->add(continuebutton);
    main_menu_group->add(exitbutton);
    main_menu_group->add(leaderbutton);

    title->setText("TITLE");
    title->setOrigin(0.5, 0);
    title->setTextSize(60);
    title->setPosition("50%", "10%");

    startbutton->setOrigin({0.5, 0.5});
    //startbutton->setIgnoreMouseEvents(true);
    startbutton->setPosition("50%", "40%");
    startbutton->onPress([&] {
        checksave = true;
        main_menu_group->setEnabled(false);
        main_menu_group->setVisible(false);
        prepare_game(window);
        main_menu_group->setEnabled(true);
        main_menu_group->setVisible(true);

    });
    startbutton->setSize(150, 50);
    startbutton->setText("NEW GAME");

    continuebutton->setOrigin({0.5, 0});
    // continuebutton->setIgnoreMouseEvents(true);
    continuebutton->setPosition("50%", tgui::bindBottom(startbutton) + 10);
    continuebutton->onPress([&] {
        checksave = true;
        if (save) load_game(window);
    });
    continuebutton->setSize(tgui::bindSize(startbutton));
    continuebutton->setText("CONTINUE");
    continuebutton->setOrigin({0.5, 0});

    ctimeStr;
    tgui::Label::Ptr date = tgui::Label::create();
    main_menu_group->add(date);
    date->setText(ctimeStr);
    date->setOrigin(0.5, 0);
    date->setPosition("50%", tgui::bindBottom(continuebutton) + 15);
    // continuebutton->setIgnoreMouseEvents(true);
    exitbutton->setPosition("50%", tgui::bindBottom(date) + 15);
    exitbutton->onPress([&] { window.close(); });
    exitbutton->setSize(tgui::bindSize(startbutton));
    exitbutton->setText("EXIT");
    exitbutton->setOrigin({0.5, 0});

    sf::Sprite ui(uitexture.getTexture());

    while (window.isOpen()) {
        if (checksave) {
            RNG::setSeed(std::chrono::system_clock::now().time_since_epoch().count());
            // Check if we have a saved game
            auto root = std::filesystem::current_path().parent_path();
            std::filesystem::create_directory(root / "sv");
            auto savepath = (root / "sv" / "sv.sav");
            if (std::filesystem::exists(savepath)) {
                save = true;
                auto sys_time = std::chrono::clock_cast<std::chrono::system_clock>(
                        std::filesystem::last_write_time(savepath));
                tt = std::chrono::system_clock::to_time_t(sys_time);
                ctimeStr = std::ctime(&tt);
                ctimeStr.pop_back(); // remove trailing '\n'
                date->setVisible(true);
                date->setText(ctimeStr);
                continuebutton->setEnabled(true);
                checksave = false;
            } else {
                save = false;
                date->setVisible(false);
                continuebutton->setEnabled(false);
                checksave = false;
            }
        }


        main_menu_group->setVisible(1);
        sf::Time time = TextureAtlas::frameClock.restart();
        double deltaT = time.asSeconds();
        while (auto event = window.pollEvent()) {

            if (event->is<sf::Event::Closed>())
                window.close();
            if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {

                auto pos = sf::Vector2<float>(
                        window.mapPixelToCoords(sf::Mouse::getPosition(window), uitexture.getView()));
                auto pos2 = sf::Vector2<float>(
                        uitexture.mapPixelToCoords(sf::Mouse::getPosition(window), window.getView()));

                auto wdg = gui.getWidgetAtPos(pos, true);
                if (wdg != nullptr) {
                    if (wdg->isEnabled()) {
                        wdg->leftMousePressed(pos);
                        wdg->leftMouseReleased(pos);
                    }
                }
            }
        }

        TextureAtlas::shader.setUniform("iResolution", sf::Vector2f(window.getSize()));
        TextureAtlas::shader.setUniform("iTime", TextureAtlas::programClock.getElapsedTime().asSeconds());
        TextureAtlas::shader.setUniform("doCurve", 0);


        window.clear(sf::Color::Black);
        uitexture.clear();
        gui.draw();
        uitexture.display();
        window.draw(ui, &TextureAtlas::shader);
        window.display();
    }
}


int main() {

    sf::RenderWindow window(sf::VideoMode({500, 500
                                          }), "TITLE", sf::Style::Default);
    window.setVerticalSyncEnabled(true);
    auto root = std::filesystem::current_path().parent_path();
    auto texturedir = root / "img";
    TextureAtlas::CreateAtlas(texturedir / ATLAS_FILENAME, ATLAS_TEXTURE_RESOLUTION);

    auto shaderdir = root / "shaders";

    if (!TextureAtlas::shader.loadFromFile(shaderdir / FRAGMENT_SHADER_FILENAME, sf::Shader::Type::Fragment)) {
        // error...
        throw std::runtime_error("Shader compilation error... :(");
        //TODO: Should log error, disable shader in settings but otherwise continue program
    }
    tgui::Gui gui{window};
    auto tguidir = root / "tgui";

    tgui::Theme::setDefault((tguidir / TGUI_THEME_NAME).make_preferred().string() + ".txt");
    tgui::Font default_font((tguidir / "PressStart2P.ttf").make_preferred().string());
    tgui::Font::setGlobalFont(default_font);
    registerEnemies();
    menu(window);

    return 0;
}
