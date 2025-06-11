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

class Entity;

using coordTuple = sf::Vector2i;

struct rowcolTuple {
    int row;
    int col;
};

struct Tile {
    bool visible = false;
    bool blocks_light = false;
    bool blocks_walking = false;
    bool discovered = false;
    // Will hold drawable for the tile?
    char what = '.';

    bool generated = false; // is it floor tile
    bool connector = false; // is it a connector
    coordTuple position;


    void make_visible();

    void make_nonvisible();

    void setPos(coordTuple pos);

    Tile();

    sparse_vector<Entity *> entities_on_tile;
};

void setVisible(coordTuple pos);

bool isBlocking(coordTuple pos);


//Holds tiles and other level-specific data. reset between floors.
class Level {

    Tile *tiles;

    Level() {};

    Level(Level &other) = delete;

public:
    static Level *instance;
    std::set<Tile *> discovered_tiles;
    std::set<Tile *> visible_tiles;
    std::mutex fovmutex;


    static Level *getInstance();

    int height, width;
    Tile *at(coordTuple pos);

    void generate(int rows, int cols);

    void reset();

    ~Level() {
        reset();
    }
    void computeOctant(coordTuple origin, const std::function<bool(coordTuple)> &is_blocking,
    const std::function<void(coordTuple)> &mark_visible, int octant);
// Calculate fov for given origin
    void computeFov(coordTuple origin, const std::function<bool(coordTuple)> &is_blocking = isBlocking,
                    const std::function<void(coordTuple)> &mark_visible = setVisible);

    bool outOfBounds(coordTuple pos)
    {
        return(pos.x<0 or pos.y<0 or pos.x>=width or pos.y >= height);
    }
};

// Mark tile at pos as visible, add it to visible and discovered tile lists




