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

//Take all the tiles and the entities on those tiles and set their inner Drawables to match their type.
void updatesprites() {
    auto grid = Grid::getInstance();
    auto level = Level::getInstance();
    for (int y = 0; y < level->height; y++) {
        for (int x = 0; x < level->width; x++) {
            auto tile = level->at({x, y});

            tile->update();
            tile->sprite->sprite.setPosition(grid->getPos(x, y));
        }
    }
    for (auto &ent: Registry::getInstance()->entities) {
        ent->updateSprite();
    }
}

void game_loop(sf::RenderWindow &window) {


    auto grid = Grid::getInstance();
    auto player = Player::getInstance();

    //Create the main render texture and it's sprite
    sf::RenderTexture render_texture({RENDER_TEXTURE_SIZE, RENDER_TEXTURE_SIZE});

    sf::Sprite ss(render_texture.getTexture());
    ss.setOrigin({RENDER_TEXTURE_SIZE / 2., RENDER_TEXTURE_SIZE / 2.});
    ss.setPosition({250, 250});
    //(i) Need to move and resize this time as the window could have changed size in the menu.

    //Take texture view, modify to center the player and zoom, set the modified view
    sf::View view_initial = render_texture.getView();
    view_initial.zoom(INITIAL_ZOOM_FACTOR);
    view_initial.setCenter(grid->getPos(player->player_pos) +
                           sf::Vector2f{0.5f * ATLAS_TEXTURE_RESOLUTION, 0.5f * ATLAS_TEXTURE_RESOLUTION});
    render_texture.setView(view_initial);

    bool moved = false;
    bool must_update_sprites = true;
    bool continue_game = true;

    //Initial fov calculation
    Level::getInstance()->computeFov(player->player_pos);

    //Time accumulator to space out turns
    int tacc = 0;

    bool game_do_turn = true;

    while (continue_game and window.isOpen()) {

        if (must_update_sprites) updatesprites();
        must_update_sprites = false;

        auto deltat = RenderVars::frameClock.restart();
        auto deltatm = deltat.asMilliseconds();
        auto deltats = deltat.asSeconds();
        tacc = tacc + deltatm;
        if (tacc > MILLISECONDS_PER_TURN) {
            tacc -= MILLISECONDS_PER_TURN;
            game_do_turn = true;
        }
        float delta_scrolled = 0;

        {
            if (!player->isPlayerTurn && game_do_turn)
                for (auto &x: Registry::systems) {
                    x->update();
                }
        }
        game_do_turn = false;
        while (auto event = window.pollEvent()) {

            if (event->is<sf::Event::Closed>())
                window.close();
            if (const auto *mouseWheelScrolled = event->getIf<sf::Event::MouseWheelScrolled>()) {
                delta_scrolled = mouseWheelScrolled->delta;
            }
        }
        sf::Vector2f delta_viewmove = {0, 0};

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
            delta_viewmove.x = -1;
        } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
            delta_viewmove.x = 1;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) {
            delta_viewmove.y = 1;
        } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) {
            delta_viewmove.y = -1;
        }
        if (delta_viewmove.x != 0 or delta_viewmove.y != 0) {
            delta_viewmove = delta_viewmove.normalized();
            delta_viewmove.x *= PAN_SPEED * deltats;
            delta_viewmove.y *= PAN_SPEED * deltats;
        }

        //set uniforms
        RenderVars::shader->setUniform("iResolution", sf::Vector2f(window.getSize()));
        RenderVars::shader->setUniform("iTime", RenderVars::programClock.getElapsedTime().asSeconds());
        RenderVars::shader->setUniform("doCurve", 1);

        window.clear();

        //Move and resize view
        sf::View viewt = render_texture.getView();
        if (viewt.getSize().x / render_texture.getSize().x < 0.1) delta_scrolled = std::min(0.f, delta_scrolled);
        if (viewt.getSize().x / render_texture.getSize().x > 1) delta_scrolled = std::max(0.f, delta_scrolled);
        auto factor = 1 + (-delta_scrolled / 10);
        viewt.zoom(factor);
        viewt.move(delta_viewmove);

        if (moved)
            viewt.setCenter(grid->getPos(player->player_pos) +
                            sf::Vector2f{0.5f * ATLAS_TEXTURE_RESOLUTION, 0.5f * ATLAS_TEXTURE_RESOLUTION});
        moved = false;
        render_texture.setView(viewt);
        render_texture.clear(sf::Color::Black);

        //Draw all sprites
        //? Maybe having one instance of each sprite and moving it to the appropriate position then
        //? drawing would be more efficient? Render static geometry once and then don't update?
        //? Regardless, this is efficient enough for now.
        auto level = Level::getInstance();
        for (int y = 0; y < level->height; y++) {
            for (int x = 0; x < level->width; x++) {
                auto tile = level->at({x, y});
                if (tile->discovered) {
                    (tile->sprite)->draw(render_texture);
                }
                if (tile->visible) {
                    for (const auto& z: tile->entities_on_tile) {
                        z->sprite->sprite.setPosition(grid->getPos(tile->position));
                        z->sprite->draw(render_texture);
                    }
                }
            }
        }

        //(i) Drawable draw order can be controlled by layers, but no need to do that here as the
        //(i) loop maintains tile->entities ordering. Will need to change when/if items are added.
        //layers[STATIC_LAYER].draw(render_texture);
        //layers[ENTITY_LAYER].draw(render_texture);

        render_texture.display();
        window.draw(ss, RenderVars::shader.get());
        window.display();

        //End the game if the player died
        if (!Player::alive) {
            //Delete save
            auto root = std::filesystem::current_path();
            auto savepath = root / ".." / "sv" / "sv.sav";
            std::filesystem::remove(savepath);
            // Player died! Game over!
            std::cout << "Player died! Game over! Press any key to return to menu.\n";
            std::cout << "Player score: " << player->score << " LVL: " << player->level << " XP: " << player->xp
                      << "\n";

            //Temporary gui to show game over message
            tgui::Gui gui(window);
            auto box = tgui::MessageBox::create();
            gui.add(box);
            box->setPosition("50%", "50%");
            box->setOrigin(0.5, 0);
            box->setText("Player score: " + std::to_string(player->score) +
                         " LVL: " + std::to_string(player->level) + " XP: " + std::to_string(player->xp));
            box->setTitle("Game Over!");
            box->addButton("Return to menu");
            bool loop = true;
            box->onButtonPress([msgBox = box.get(), &loop](const tgui::String &button) {


                loop = false;
            });
            while (loop) {
                box->setVisible(true);
                while (auto event = window.pollEvent()) {
                    gui.handleEvent(*event);
                    if (event->is<sf::Event::Closed>())
                        window.close();
                }
                window.clear();

                window.draw(ss, RenderVars::shader.get());
                gui.draw();

                window.display();
            }
            return;
        }

        //If it's the player turn
        if (Player::getInstance()->isPlayerTurn) {
            //Assume correct inputs
            game_do_turn = false;
            player->isPlayerTurn = false;

            //! SFML doesn't seem to have a "Get key pressed" so I can't do a switch statement here
            //! and need this ugly if/elif spam.
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
                player->processMove({0, -1});
            else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
                player->processMove({-1, 0});
            else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
                player->processMove({0, 1});
            else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
                player->processMove({1, 0});
            else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Q))
                player->processMove({-1, -1});
            else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::E))
                player->processMove({1, -1});
            else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Z))
                player->processMove({-1, 1});
            else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::C))
                player->processMove({1, 1});
            else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::X))
                continue_game = false;
            else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::M))
                CombatSystem::damageraw(Player::player_id, 200);
            else player->isPlayerTurn = true; //(i) If no valid input, redo the turn.
            if (!player->isPlayerTurn) {
                std::cout << "Player's turn has finished! \n";

                moved = true;
                game_do_turn = true;
            }
            //If players turn ended the level
            if (LevelManager::getInstance()->stage_complete) {
                LevelManager::getInstance()->next_stage();
                must_update_sprites = true;
                //(i) If the game completes the level manager will re-set the stage_complete flag and
                //(i) trigger player death, so we can use this state to end the game.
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
                    box->setPosition("50%", "50%");
                    box->setOrigin(0.5, 0);
                    box->setText("You reached the end of the dungeon! Player score: " + std::to_string(player->score) +
                                 " LVL: " + std::to_string(player->level) + " XP: " + std::to_string(player->xp));
                    box->setTitle("Game Over!");
                    box->addButton("Return to menu");
                    bool loop = true;
                    box->onButtonPress([msgBox = box.get(), &loop](const tgui::String &button) {


                        loop = false;
                    });
                    while (loop) {
                        box->setVisible(true);
                        while (auto event = window.pollEvent()) {
                            gui.handleEvent(*event);
                            if (event->is<sf::Event::Closed>())
                                window.close();
                        }
                        window.clear();

                        window.draw(ss, RenderVars::shader.get());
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
    Registry::clearSystems();
}

void prepare_game(sf::RenderWindow &window) {

    //Prepare registry
    auto reg = Registry::getInstance();
    reg->AddSystem<ActorSystem>();
    reg->AddSystem<CombatSystem>();

    // Init player
    Player::init();

    auto player = Player::getInstance();
    auto lm = LevelManager::getInstance();
    lm->stage = 0;
    lm->stage_complete = 0;
    //Advance stage
    lm->next_stage();

    //(i)This is a new game so we don't want to grant the player 1000 points for "completing" a level
    player->score -= 1000;

    player->player_pos = Level::getInstance()->entrance;
    Registry::entities.get(player->player_id)->putOnTile(player->player_pos);

    start_game(window);
}

void load_game(sf::RenderWindow &window) {

    //Load save
    Save loaded = Save::load();

    //Prepare RNG
    std::mt19937 restored;

    //Load RNG state from file
    //(i) <random>'s generators store their inner state as an array of uint32_t's, that can be
    //(i) saved/loaded using the stream operators << and >>.
    std::stringstream sd;
    for (uint32_t val: loaded.SEED) {
        sd << val << " ";
    }
    sd >> restored;
    RNG::getInstance()->generator = restored;
    auto reg = Registry::getInstance();

    //Prepare systems for registry
    reg->AddSystem<ActorSystem>();
    reg->AddSystem<CombatSystem>();

    //Initialise player
    Player::init();

    auto player = Player::getInstance();
    auto lm = LevelManager::getInstance();
    auto player_combat = Registry::getInstance()->getComponentDataArray<CombatComponent>()->get(Player::player_id);

    //Load stats from file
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

    //Tell level manager to advance the stage (regenerate the saved map)
    lm->next_stage();
    Registry::entities.get(player->player_id)->putOnTile(player->player_pos);

    //Game time!
    start_game(window);
    Level::getInstance()->reset();
    Player::unload();
    Registry::clearEntities();
    Registry::clearSystems();

}

void menuLoop(sf::RenderWindow &window) {
    bool check_if_save_exists = true;
    bool save_exists = false;

    //? Could be ::high_resolution_clock, but doesn't matter that much
    RNG::setSeed(std::chrono::system_clock::now().time_since_epoch().count());

    //For holding save time data later
    std::time_t tt;
    std::string ctimeStr;

    //Create texture that menu elements will draw to
    sf::RenderTexture uitexture({500, 500});
    //Create a gui on that texture
    tgui::Gui gui(uitexture);

    //Create ui element instances
    tgui::Label::Ptr title = tgui::Label::create();
    tgui::Button::Ptr startbutton = tgui::Button::create();
    tgui::Button::Ptr continuebutton = tgui::Button::create();
    tgui::Button::Ptr exitbutton = tgui::Button::create();
    tgui::Button::Ptr leaderbutton = tgui::Button::create();

    //Create group, add all elements to group
    auto main_menu_group = tgui::Group::create();
    gui.add(main_menu_group);
    main_menu_group->add(title);
    main_menu_group->add(startbutton);
    main_menu_group->add(continuebutton);
    main_menu_group->add(exitbutton);
    main_menu_group->add(leaderbutton);
    //(i) Technically the group is not needed yet, but if I want to have more windows in the menu,
    //(i) adding all of them to separate groups and simply hiding one while showing the others is a
    //(i) neat way to do that.

    //Set label position & other variables
    title->setText("TITLE");
    title->setOrigin(0.5, 0);
    title->setTextSize(60);
    title->setPosition("50%", "10%");

    //Set button variables, functions.
    //(i) Start button is anchored to the bottom of the label, and then the other buttons are
    //(i) anchored to the bottom of the next one, so this all scales dynamically :)
    startbutton->setOrigin({0.5, 0.5});
    startbutton->setPosition("50%", "40%");
    startbutton->onPress([&] {
        check_if_save_exists = true;
        main_menu_group->setEnabled(false);
        main_menu_group->setVisible(false);
        prepare_game(window);
        main_menu_group->setEnabled(true);
        main_menu_group->setVisible(true);

    });
    startbutton->setSize(150, 50);
    startbutton->setText("NEW GAME");

    continuebutton->setOrigin({0.5, 0});
    continuebutton->setPosition("50%", tgui::bindBottom(startbutton) + 10);
    continuebutton->onPress([&] {
        check_if_save_exists = true;
        if (save_exists) load_game(window);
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

    exitbutton->setPosition("50%", tgui::bindBottom(date) + 15);
    exitbutton->onPress([&] { window.close(); });
    exitbutton->setSize(tgui::bindSize(startbutton));
    exitbutton->setText("EXIT");
    exitbutton->setOrigin({0.5, 0});

    //Create sprite to display the ui texture
    //(i) No need to set size and position - all sprites start with origin (0,0) and the size of
    //(i) their texture placed at (0,0), so this fits the whole initial window (500,500) and then
    //(i) the sprite scales with the window.
    sf::Sprite ui(uitexture.getTexture());

    //Set up drawable for the menu torch effects
    AnimatedDrawable menuSconce(12, 4);

    auto root = std::filesystem::current_path().parent_path();
    std::filesystem::create_directory(root / "sv");
    auto savepath = (root / "sv" / "sv.sav");

    while (window.isOpen()) {
        if (check_if_save_exists) {
            RNG::setSeed(std::chrono::system_clock::now().time_since_epoch().count());

            // Check if we have a saved game
            if (std::filesystem::exists(savepath)) {
                save_exists = true;

                //Get last write time, cast to system_clock::time_point, cast that to time_t,
                //print the time_t to a variable and then remove the last char from the variable.
                auto sys_time = std::chrono::clock_cast<std::chrono::system_clock>(
                        std::filesystem::last_write_time(savepath));
                tt = std::chrono::system_clock::to_time_t(sys_time);
                ctimeStr = std::ctime(&tt);
                ctimeStr.pop_back(); // remove trailing '\n'

                //Show date and allow continuing.
                date->setVisible(true);
                date->setText(ctimeStr);
                continuebutton->setEnabled(true);

                //Don't check again unless a game starts
                check_if_save_exists = false;

            } else {
                //Disable continuing and hide the date
                save_exists = false;
                date->setVisible(false);
                continuebutton->setEnabled(false);
                check_if_save_exists = false;
            }
        }

        //Make sure the UI is visible
        main_menu_group->setVisible(true);

        //New frame! Update deltaT
        //(i) Not strictly needed here, but it's a good idea to restart the frameClock often so that
        //(i) it's next user doesn't get a huge deltaT
        sf::Time time = RenderVars::frameClock.restart();
        double deltaT = time.asSeconds();

        while (auto event = window.pollEvent()) {

            if (event->is<sf::Event::Closed>())
                window.close();
            if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {

                //(i) Normally, TGUI does not handle it's render target resizing correctly.
                //(i) I solve this by intercepting the mouse press event (could do the same for hover)
                //(i) and transforming the coordinates according to the window size. Only then the event
                //(i) gets passed to the gui.

                auto pos = sf::Vector2<float>(
                        window.mapPixelToCoords(sf::Mouse::getPosition(window), uitexture.getView()));

                auto wdg = gui.getWidgetAtPos(pos, true);
                if (wdg != nullptr) {
                    if (wdg->isEnabled()) {
                        //(i) Need to press and release for a full "click" event AFAIK
                        wdg->leftMousePressed(pos);
                        wdg->leftMouseReleased(pos);
                    }
                }
            }
        }

        //Set shader uniforms
        //! TGUI does NOT like to be curved in the fragment shader.
        RenderVars::shader->setUniform("iResolution", sf::Vector2f(window.getSize()));
        RenderVars::shader->setUniform("iTime", RenderVars::programClock.getElapsedTime().asSeconds());
        RenderVars::shader->setUniform("doCurve", 0);


        window.clear(sf::Color::Black);
        uitexture.clear();
        gui.draw();

        //Draw fire on the left, move to the right, draw again
        menuSconce.sprite.setOrigin({8, 0});
        menuSconce.sprite.setPosition({80, 80});
        menuSconce.sprite.setScale({2, 2});
        menuSconce.draw(uitexture);
        menuSconce.sprite.setPosition({420, 80});
        menuSconce.draw(uitexture);

        //Render to texture buffer
        uitexture.display();

        //Draw sprite with texture using the shader for the whole screen to back buffer
        window.draw(ui, RenderVars::shader.get());

        //Swap buffers
        window.display();
    }
}


int main() {

    sf::RenderWindow window(sf::VideoMode({500, 500
                                          }), "TITLE", sf::Style::Default);
    window.setVerticalSyncEnabled(true);

    // Set up asset paths
    std::filesystem::path root = std::filesystem::current_path().parent_path();
    std::filesystem::path texturedir = root / "img";
    std::filesystem::path tguidir = root / "tgui";
    std::filesystem::path shaderdir = root / "shaders";

    //Load texture file
    RenderVars::CreateAtlas(texturedir / ATLAS_FILENAME, ATLAS_TEXTURE_RESOLUTION);
    //Load & compile shader
    if (!RenderVars::shader->loadFromFile(shaderdir / FRAGMENT_SHADER_FILENAME, sf::Shader::Type::Fragment)) {
        // error...
        throw std::runtime_error("Shader compilation error!");
    }

    //! Must be created to set font even if we don't need a gui here!
    tgui::Gui gui(window);

    //Set tgui default style to my custom pixelated dark version
    tgui::Theme::setDefault((tguidir / TGUI_THEME_NAME).make_preferred().string() + ".txt");
    //Load font; PressStart2P is 100% free to use for all purposes
    tgui::Font default_font((tguidir / "PressStart2P.ttf").make_preferred().string());
    //Set default font for all TGUI GUI's
    tgui::Font::setGlobalFont(default_font);
    //Load enenemy defs from enemytypes
    registerEnemies();
    //Run menu loop
    menuLoop(window);
    RenderVars::Shutdown();
    return 0;
}
