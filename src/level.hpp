//
// Created by mkowa on 01.06.2025.
//

#pragma once


#include <functional>
#include <set>
#include <stdexcept>
#include <cmath>
#include <future>

#include "vector.hpp"
#include "sparse.hpp"
#include "levelgeneration.hpp"
#include "rendering.hpp"

class Generator;
class Entity;

struct Tile {
    bool visible = false;
    bool blocks_light = false;
    bool blocks_walking = false;
    bool discovered = false;
    // Will hold drawable for the tile?
    char what = '.';
    std::shared_ptr<AtlasDrawable> sprite;
    tile_types type;

    bool generated = false; // is it floor tile
    bool connector = false; // is it a connector
    coordTuple position;

    void update();

    void make_visible();

    void make_nonvisible();

    void setPos(coordTuple pos);

    Tile();

    sparse_vector<std::shared_ptr<Entity>> entities_on_tile;
};

void setVisible(coordTuple pos);

bool isBlocking(coordTuple pos);


//Holds tiles and other level-specific data. reset between floors.
class Level {

    Tile *tiles = nullptr;

    Level() {};

    Level(Level &other) = delete;

public:

    std::vector<Room> rooms;
    static Level *instance;
    std::set<Tile *> discovered_tiles;
    std::set<Tile *> visible_tiles;
    std::mutex fovmutex;
    coordTuple entrance = {-1,-1};
    coordTuple exit = {-1,-1};

    static Level *getInstance();

    int height, width;
    Tile *at(coordTuple pos);

    void generate(int rows, int cols, Generator g);

    void reset();

    ~Level() {
        reset();
    }

// Calculate fov for given origin
    void computeFov(coordTuple origin, const std::function<bool(coordTuple)> &is_blocking = isBlocking,
                    const std::function<void(coordTuple)> &mark_visible = setVisible);

    bool outOfBounds(coordTuple pos);
};

// Mark tile at pos as visible, add it to visible and discovered tile lists




