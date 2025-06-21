//
// Created by mkowa on 09.06.2025.
//

#include "levelgeneration.hpp"
#include "enemy.hpp"
#include "coinflip.hpp"

void uncarve(coordTuple &pos) {
    auto level = Level::getInstance();
    level->at(pos)->generated = false;
    level->at(pos)->what = 'X';
    level->at(pos)->type = tile_types::wall;
    level->at(pos)->blocks_light = true;
    level->at(pos)->blocks_walking = true;
}

bool doOverlap(Room first, Room other) {

    if (first.posx + first.width <= other.posx
        or other.posx + other.width <= first.posx
        or first.posy + first.height <= other.posy
        or other.posy + other.height <= first.posy)
        return false;

    return true;
}

void Generator::makeEntrance(Room &r) {
    r.isEntrance = true;

    coordTuple midpoint = {r.posx + r.width / 2, r.posy + r.height / 2};

    auto level = Level::getInstance();
    auto pos = level->at(midpoint);
    pos->what = 'e';
    pos->type = tile_types::stair_up;

    for (auto &dir: diagonal) {
        auto tpos = level->at(midpoint + dir);
        tpos->what = 't';
        tpos->type = tile_types::brazier;
    }

    // Remove all rooms that cant get here!

    r.isEntrance = true;
    level->entrance = midpoint;

}

void Generator::makeExit(Room &r) {
    coordTuple midpoint = {r.posx + r.width / 2, r.posy + r.height / 2};
    auto level = Level::getInstance();
    auto pos = level->at(midpoint);
    pos->what = 'E';
    pos->type = tile_types::stair_down;
    for (auto &dir: diagonal) {
        auto tpos = level->at(midpoint + dir);
        tpos->what = 't';
        tpos->type = tile_types::brazier;
    }
    level->exit = midpoint;
    r.isExit = true;
}


void Generator::carve(coordTuple pos) {
    auto level = Level::getInstance();
    level->at(pos)->what = '.';
    level->at(pos)->type = tile_types::surface;
    level->at(pos)->blocks_light = false;
    level->at(pos)->blocks_walking = false;
    level->at(pos)->generated = true;

    _regions[pos.y * level->width + pos.x] = current_region;
}

void Generator::addRooms() {
    std::uniform_int_distribution dist1(roomMinSize / 2 + 1, 3 + roomExtraSize - 1);
    //
    auto level = Level::getInstance();
    for (int i = 0; i < numRoomTries; i++) {
        int size = dist1(RNG::getInstance()->generator) * 2 + 1;
        std::uniform_int_distribution dist2(0, 1 + (size / 2) - 1);
        int rectangularity = dist2(RNG::getInstance()->generator) * 2;
        int width = size;
        int height = size;
        if (flipCoin()) {
            width += rectangularity;
        } else if (flipCoin()) height += rectangularity;

        std::uniform_int_distribution dist3(0, ((level->width - width) / 2) - 1);
        std::uniform_int_distribution dist4(0, ((level->height - height) / 2) - 1);

        int x = dist3(RNG::getInstance()->generator) * 2 + 1;
        int y = dist4(RNG::getInstance()->generator) * 2 + 1;

        Room room(x, y, width, height);
        bool overlaps = false;
        for (auto &r: rooms) {
            if (doOverlap(room, r)) {//(room.distanceTo(r) <= 0) {
                overlaps = true;
                break;
            }
        }
        if (overlaps) continue;
        rooms.push_back(room);
        startRegion();
        for (int dy = 0; dy < height; dy++)
            for (int dx = 0; dx < width; dx++) {
                coordTuple ct(x + dx, y + dy);
                carve(ct);
            }
    }

}

bool Generator::canCarve(coordTuple pos, coordTuple dir) {
    auto level = Level::getInstance();
    //if(level->outOfBounds(pos)) return false;
    if (level->outOfBounds(pos + dir + dir + dir)) return false;
    return !level->at(pos + dir + dir)->generated;

}

void Generator::growMaze(coordTuple start) {
    std::list<coordTuple> cells;
    coordTuple lastDir(-2137, -2137);
    startRegion();
    carve(start);

    cells.push_back(start);
    while (!cells.empty()) {
        auto cell = cells.back();
        std::unordered_set<coordTuple> unmadeCells;
        for (auto x: cardinal) {
            if (canCarve(cell, x)) unmadeCells.insert(x);
        }
        if (!unmadeCells.empty()) {
            coordTuple dir(0, 0);
            if (unmadeCells.contains(lastDir) && percentileRoll(windingPercent)) {
                dir = lastDir;
            } else {
                auto len = unmadeCells.size();
                unmadeCells.insert({-5, -5});
                auto it = unmadeCells.find({-5, -5});
                it++;
                if (it == unmadeCells.end()) it = unmadeCells.begin();
                dir = *it;
            }
            carve(cell + dir);
            carve(cell + dir + dir);

            cells.push_back(cell + dir + dir);
            lastDir = dir;
        } else {
            cells.pop_back();
            lastDir = {-5, -5};
        }

    }
}

void Generator::addJunction(coordTuple pos, Generator::dir type) {
    tile_types tile_type;
    type == horizontal ? tile_type = tile_types::door_hor : tile_type = tile_types::door_ver;
    auto level = Level::getInstance();
    level->at(pos)->what = 'd';
    level->at(pos)->type = tile_type;
    level->at(pos)->blocks_light = true;
    level->at(pos)->blocks_walking = false;
    level->at(pos)->generated = true;
    level->at(pos)->connector = true;
}

void Generator::merge(std::map<int, int> &map, int what, int with) {
    for (auto &[x, y]: map) {
        if (y == what) y = with;
    }
}

void Generator::removeDeadEnds() {
    bool done = false;
    auto level = Level::getInstance();

    while (!done) {
        done = true;
        for (int y = 1; y < level->height - 1; y++)
            for (int x = 1; x < level->width - 1; x++) {
                coordTuple pos(x, y);
                if (!level->at(pos)->generated) continue;

                // If it only has one exit, it's a dead end.
                int exits = 0;
                for (auto &dir: cardinal) {
                    if (level->at(pos + dir)->generated) exits++;
                }

                if (exits > 1) continue;

                done = false;

                uncarve(pos);
            }
    }
}

void Generator::BFS(const std::map<int, std::set<int>> &graph, std::set<int> &visited) {
    std::queue<int> Q;
    visited.insert(0);
    Q.push(0);
    while (!Q.empty()) {
        auto v = Q.back();
        Q.pop();
        for (auto &x: graph.at(v)) {
            if (!visited.contains(x)) {
                visited.insert(x);
                Q.push(x);
            }
        }
    }
}

void Generator::connectRegions() {
    // Find all of the tiles that can connect two (or more) _regions.
    std::unordered_map<coordTuple, std::set<int>> connectorRegions;

    std::unordered_map<coordTuple, dir> connectorDir;
    auto level = Level::getInstance();
    for (int y = 1; y < level->height - 1; y++)
        for (int x = 1; x < level->width - 1; x++) {
            coordTuple pos = {x, y};
            if (level->at(pos)->generated) continue;
            std::set<int> regions;
            dir type;
            for (auto &direction: cardinal) {
                auto posplusdir = pos + direction;
                int region;
                if (!level->outOfBounds(posplusdir))
                    region
                            = _regions[posplusdir.y * level->width + posplusdir.x];
                else region = -1;
                if (region != -1) {
                    regions.insert(region);
                    if (direction == DIR_SOUTH || direction == DIR_NORTH) {
                        type = horizontal;
                    } else type = vertical;
                }

            }
            if (regions.size() < 2) continue;
            connectorRegions[pos] = regions;
            connectorDir[pos] = type;
        }
    auto ks = std::views::keys(connectorRegions);
    std::vector<coordTuple> connectors{ks.begin(), ks.end()};
    std::map<int, int> merged;
    std::set<int> openRegions;
    std::map<int, std::set<int>> graph;

    for (int i = 0; i <= current_region; i++) {
        merged[i] = i;
        openRegions.insert(i);
        graph[i] = std::set<int>();
    }
    while (!connectors.empty()) {
        auto where = randomSizeTBetweenInclusive((connectors.size()) - 1);
        auto connector = connectors[where];
        addJunction(connector, connectorDir[connector]);
// Check if done is:
// do breath first search, if graph is connected we dont need no more connections, maybe allow some with a small chance
        auto regions = connectorRegions[connector];
        auto dest = *regions.begin();

        for (auto &x: regions) //regions
        {
            for (auto &y: regions) //regions
            {
                graph[x].insert(y);
            }
            //openRegions.erase(x);
        }
        // erase duplicate connectors
        auto sd = std::remove_if(connectors.begin(), connectors.end(), [&](coordTuple pos) {
            if (connector.y == 6 and pos.y == 6) {
                std::cout << "a";
            }

            if (euclideanDistance(connector, pos) <= 1) {
                return true;
            }
            {
                if (connectorRegions[connector] == connectorRegions[pos]) {
                    if (percentileRoll(extraConnectorChance)) {
                        bool collides = false;
                        for (auto &dir: cardinal) {
                            auto dirplus = pos + dir;
                            if (level->at(dirplus)->connector) {
                                collides = true;
                                break;
                            }

                        }
                        if (!collides) addJunction(pos, connectorDir[pos]);
                    }
                    return true;
                }
            }
            return false;
        });
        connectors.erase(sd, connectors.end());
        connectors.shrink_to_fit();
        // check if done
        std::set<int> visited;
        //...
        BFS(graph, visited);

        if (visited.size() == current_region - 1) break;

        /*erase_if(connectors,[&] (coordTuple pos) {

                     if (euclideanDistance(connector, pos) <= 2) return true;
                     auto formerregions = connectorRegions[pos];
                     std::set<int> newRegions;
                     for(auto &r : formerregions)
                     {
                         newRegions.insert(merged[r]);
                     }
                     if(newRegions.size()>1) return false;
                     if(percentileRoll(extraConnectorChance)) addJunction(pos);
                     return true;
        });*/

    }
    //a
}

void decorate(Room &room) {

    auto level = Level::getInstance();
    if (flipCoin()) //Will this be a lit room?
    {
        auto makebrazier = [&level](coordTuple pos) {
            auto tpos = level->at(pos);
            tpos->what = 't';
            tpos->type = tile_types::brazier;
        };

        //Light offset
        int offset = flipCoin();
        // "top" and bottom
        coordTuple roomOrigin = {room.posx, room.posy};
        for (int dx = 0; dx < room.width / 2; dx++) {
            coordTuple currentTilel = {roomOrigin.x + dx, roomOrigin.y};
            coordTuple currentTilemirrorl = {roomOrigin.x + room.width - 1 - dx, roomOrigin.y};

            coordTuple currentTiler = {roomOrigin.x + dx, roomOrigin.y + room.height - 1};
            coordTuple currentTilemirrorr = {roomOrigin.x + room.width - 1 - dx, roomOrigin.y + room.height - 1};

            if (dx % 2 != offset) continue;

            bool coversdoorl = false;
            bool coversdoorr = false;
            for (auto &dir: cardinal) {
                if (!coversdoorl) {
                    if (level->at(currentTilel + dir)->connector ||
                        level->at(currentTilemirrorl + dir)->connector) {
                        coversdoorl = true;
                    }
                    if (!coversdoorr) {
                        if (level->at(currentTiler + dir)->connector ||
                            level->at(currentTilemirrorr + dir)->connector) {
                            coversdoorr = true;
                        }
                    }
                    if (coversdoorr && coversdoorl) break;
                }
            }
            if (!coversdoorl) {
                if (flipCoin()) {
                    makebrazier(currentTilel);
                    makebrazier(currentTilemirrorl);
                }
            }
            if (!coversdoorr) {
                if (flipCoin()) {
                    makebrazier(currentTiler);
                    makebrazier(currentTilemirrorr);
                }
            }
        }


        for (int dy = 0; dy < room.height / 2; dy++) {
            coordTuple currentTilel = {roomOrigin.x, roomOrigin.y + dy};
            coordTuple currentTilemirrorl = {roomOrigin.x, room.height - 1 - dy + roomOrigin.y};

            coordTuple currentTiler = {roomOrigin.x + room.width - 1, roomOrigin.y + dy};
            coordTuple currentTilemirrorr = {roomOrigin.x + room.width - 1, room.height - 1 - dy + roomOrigin.y};

            if (dy % 2 != offset) continue;

            bool coversdoorl = false;
            bool coversdoorr = false;
            for (auto &dir: cardinal) {
                if (!coversdoorl) {
                    if (level->at(currentTilel + dir)->connector ||
                        level->at(currentTilemirrorl + dir)->connector) {
                        coversdoorl = true;
                    }
                    if (!coversdoorr) {
                        if (level->at(currentTiler + dir)->connector ||
                            level->at(currentTilemirrorr + dir)->connector) {
                            coversdoorr = true;
                        }
                    }
                    if (coversdoorr && coversdoorl) break;
                }
            }
            if (!coversdoorl) {
                if (flipCoin()) {
                    makebrazier(currentTilel);
                    makebrazier(currentTilemirrorl);
                }
            }
            if (!coversdoorr) {
                if (flipCoin()) {
                    makebrazier(currentTiler);
                    makebrazier(currentTilemirrorr);
                }
            }
        }


    }
}

void addEnemyToRoom(const Room &room, const std::string &enemy_name) {
    int room_x = room.posx;
    int room_y = room.posy;
    coordTuple pos(-1, -1);
    while (true) {
        int dx = randomSizeTBetweenInclusive(room.width - 1);
        int dy = randomSizeTBetweenInclusive(room.height - 1);
        pos = {room_x + dx, room_y + dy};
        if (!Level::getInstance()->at(pos)->blocks_walking) break;
    }
    EnemyFactory::spawn(enemy_name, pos);
}


std::vector<Room> Generator::generate() {

    auto level = Level::getInstance();
    if (level->width % 2 == 0 or level->height % 2 == 0) {
        throw std::runtime_error("Generated level must be odd-sized!");
    }
    _regions = new int[level->width * level->height];
    for (int y = 0; y < level->height; y++)
        for (int x = 0; x < level->width; x++) {
            level->at({x, y})->what = '#';
            level->at({x, y})->blocks_walking = true;
            level->at({x, y})->blocks_light = true;
            level->at({x, y})->type=tile_types::wall;
            _regions[y * level->width + x] = -1;

        }
    addRooms();
    // Fill in all of the empty space with mazes.
    for (int y = 1; y < level->height; y += 2)
        for (int x = 1; x < level->width; x += 2) {

            if (level->at({x, y})->generated) continue;
            growMaze({x, y});

        }
    connectRegions();
    removeDeadEnds();
    // Find best room for entrance
    //std::ranges::sort();
    std::ranges::sort(rooms, std::ranges::greater{},
                      [](auto const &r) { return r.height * r.width; });
    auto entroom = rooms.begin();
    makeEntrance(*entroom);
    std::vector<std::thread> threads;

    std::unordered_map<coordTuple, std::promise<size_t>> distances_p;
    std::unordered_map<coordTuple, std::future<size_t>> distances_f;
    std::unordered_map<coordTuple, size_t> distances;

    for (const auto &r: rooms) {
        distances_p[{r.posx, r.posy}] = std::promise<size_t>();
        distances_f[{r.posx, r.posy}] = (distances_p[{r.posx, r.posy}].get_future());
    }

    for (auto &room: rooms) {
        threads.emplace_back([entroom](Room r, std::promise<size_t> &&prom) {
            prom.set_value(astar_pathfind(
                    {entroom->posx + (entroom->width / 2),
                     entroom->posy + (entroom->height / 2)},
                    {r.posx + (r.width / 2), r.posy + (r.height / 2)}, taxicabDistance).size());
        }, room, std::move(distances_p[{room.posx, room.posy}]));
    }

    for (auto &room: rooms) {
        distances[{room.posx, room.posy}] = distances_f[{room.posx, room.posy}].get();
    }

    for (auto &t: threads) {
        t.join();
    }


    auto invalid_rooms = std::ranges::remove_if(rooms, [](const size_t &x) {
                                                    return x == 0;
                                                },
                                                [&distances](const Room &r) {
                                                    return distances[{r.posx, r.posy}];
                                                });

    for (auto &invalid_room: invalid_rooms) {
        for (int dy = 0; dy < invalid_room.height; dy++)
            for (int dx = 0; dx < invalid_room.width; dx++) {
                coordTuple ct(invalid_room.posx + dx, invalid_room.posy + dy);
                uncarve(ct);
            }
    }

    rooms.erase(invalid_rooms.begin(), invalid_rooms.end());
    if (rooms.size() < min_room_count) {
        rooms.clear();
        delete _regions;
        _regions = nullptr;
        return generate();
    }

    auto extroom = std::ranges::max_element(rooms, std::ranges::less{},
                                            [&distances](auto const &r) {
                                                return distances[{r.posx, r.posy}];
                                            });


    makeExit(*extroom);

    //threads.clear();
    for (auto &room: rooms) {
       // threads.emplace_back(decorate, std::ref(room));
        decorate(room);
    }
   // for (auto &t: threads) {
    //    t.join();
   // }

    // If no room is exit/entrance, something broke.
    bool ent, ex;
    ent = false;
    ex = false;
    for (auto &r: rooms) {
        if (r.isEntrance) ent = true;
        if (r.isExit) ex = true;
        if (ent and ex) break;
    }
    if (!ex or !ent) {
        rooms.clear();
        delete _regions;
        _regions = nullptr;
        return generate();
    }

    auto enemy_type_count = EnemyFactory::map.size();
    //Enemy time!
    auto enemy_points_remaining = enemy_points;
    while (enemy_points_remaining > 0) {
        //Pick random enemy
        auto it = EnemyFactory::map.begin();
        std::advance(it, randomSizeTBetweenInclusive(enemy_type_count-1));
        //Can it be afforded?
        if (it->second.cost <= enemy_points_remaining) {
            // If so, place in random room
            Room room{1, 1, 1, 1};
            while (true) {
                room = rooms[randomSizeTBetweenInclusive(rooms.size()-1)];
                if (!room.isEntrance) break;
            }
            addEnemyToRoom(room, it->first);
            //Deduce cost
            enemy_points_remaining -= it->second.cost;

        }
    }

    return rooms;
}

