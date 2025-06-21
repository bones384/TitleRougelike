//
// Created by mkowa on 02.06.2025.
//
#include "level.hpp"
#include "entity.hpp"
#include "levelgeneration.hpp"
#include <ranges>
#include <algorithm>


void Tile::make_visible() {
    //std::cout << "Absolute x:" << position.x << ",y:" << position.y << " Made visible." << '\n';
    //what='M';
    visible = true;
    discovered = true;
    for (const auto& x: entities_on_tile) {
        if(!x->discovered) { x->onDiscovered(x->id);}
        x->discovered = true;

    }
}

void Tile::make_nonvisible() {
    visible = false;
}

void Tile::setPos(coordTuple pos) {
    position = pos;
}

Tile::Tile() : position(0, 0) {
    entities_on_tile.reserve(1);
}

void Tile::update() {
    if(type==tile_types::brazier)
    {
        sprite = std::make_shared<AnimatedDrawable>(AnimatedDrawable((int)type,4));
    }
    else sprite = std::make_shared<AtlasDrawable>(AtlasDrawable((int)type));
}

Level *Level::instance = nullptr;

Level *Level::getInstance() {
    if (instance == nullptr) {
        instance = new Level();
    }
    return instance;
}


struct Shadow {
    double start, end;

    bool contains(Shadow other) const {
        return start <= other.start && end >= other.end;
    }


    Shadow(const double &s, const double &e) : start(s), end(e) {};

};

/// Creates a shadow that corresponds to the projected
/// silhouette of the tile at row,col
Shadow projectTile(int row, int col) {
    double topLeft = 1. * col / ((1. * row + 2.));
    double bottomRight = (1. * col + 1.) / ((1. * row + 1.));
    return {topLeft, bottomRight};
}

coordTuple transformOctant(int row, int col, int octant) {
    switch (octant) {
        case 0:
            return {col, -row};
        case 1:
            return {row, -col};
        case 2:
            return {row, col};
        case 3:
            return {col, row};
        case 4:
            return {-col, row};
        case 5:
            return {-row, col};
        case 6:
            return {-row, -col};
        case 7:
            return {-col, -row};
    }
}

class ShadowLine {
    std::list<Shadow> shadows;


public:
    bool isFullShadow() {
        if (shadows.size() != 1) return false;
        return shadows.front().start == 0 && shadows.front().end == 1;
    }

    bool isInShadow(Shadow projection) {

        if (std::ranges::any_of(shadows.begin(), shadows.end(),
                                [&projection](Shadow &s) { return s.contains(projection); }))
            return true;
        return false;
    }

    void add(const Shadow &shadow) {
        std::list<Shadow>::iterator it;
        for (it = shadows.begin(); it != shadows.end(); it++) {
            if (it->start >= shadow.start) break;
        }
        // The new shadow is going here. See if it overlaps the
        // previous or next.
        std::optional<Shadow *> overlappingPrevious;
        if (it != shadows.begin()) {
            if (std::prev(it)->end > shadow.start) {
                overlappingPrevious = &*std::prev(it);
            }
        }

        std::optional<Shadow *> overlappingNext;
        if (it != shadows.end())
            if (it->start < shadow.end) {
                overlappingNext = &*it;
            }

        // Insert and unify with overlapping shadows.
        if (overlappingNext.has_value()) {
            if (overlappingPrevious.has_value()) {
                // Overlaps both, so unify one and delete the other.
                overlappingPrevious.value()->end = overlappingNext.value()->end;
                shadows.erase(it);
            } else {
                // Overlaps the next one, so unify it with that.
                overlappingNext.value()->start = shadow.start;
            }
        } else {
            if (overlappingPrevious.has_value()) {
                // Overlaps the previous one, so unify it with that.
                overlappingPrevious.value()->end = shadow.end;
            } else {
                // Does not overlap anything, so insert.
                shadows.insert(it, shadow);
            }
        }
    }
};

void computeOctant(coordTuple origin, const std::function<bool(coordTuple)> &is_blocking,
                   const std::function<void(coordTuple)> &mark_visible, int octant) {
    ShadowLine line;
    bool fullshadow = false;
    auto level = Level::getInstance();
    for (int row = 1;; row++) {
        auto pos = origin + transformOctant(row, 0, octant);
        if (level->outOfBounds(pos)) break;
        for (int col = 0; col <= row; col++) {
            pos = origin + transformOctant(row, col, octant);
            if (level->outOfBounds(pos)) break;
            if (!fullshadow) {
                Shadow projection = projectTile(row, col);
                bool visible = !line.isInShadow(projection);
                if (visible) {
                    setVisible(pos);
                    if (is_blocking(pos)) {
                        line.add(projection);
                        fullshadow = line.isFullShadow();
                    }
                }
            }
        }
    }
}

void Level::computeFov(coordTuple origin, const std::function<bool(coordTuple)> &is_blocking,
                       const std::function<void(coordTuple)> &mark_visible) {

    visible_tiles.clear();
    for (int i = 0; i < height * width; i++) {
        tiles[i].make_nonvisible();
    }
    mark_visible(origin);
    std::vector<std::thread> t;
    for (int i = 0; i < 8; i += 2) {
        t.emplace_back(computeOctant, origin, std::ref(is_blocking), std::ref(mark_visible), i);
    }
    for (auto &th: t) {
        th.join();
    }
    t.clear();
    for (int i = 1; i < 8; i += 2) {
        t.emplace_back(computeOctant, origin, std::ref(is_blocking), std::ref(mark_visible), i);
    }
    for (auto &th: t) {
        th.join();
    }
}


void Level::reset() {
    height = -1;
    width = -1;
    discovered_tiles.clear();
    visible_tiles.clear();
    if (tiles != nullptr) {
        delete [] tiles;
        tiles = nullptr;
    }

}

void Level::generate(int cols, int rows, Generator g) {
    std::scoped_lock lock(Level::getInstance()->fovmutex);
    height = rows;
    width = cols;
    tiles = new Tile[rows * cols];
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            tiles[y * width + x].setPos({x, y});
        }
    }
    rooms = g.generate();
}

Tile *Level::at(coordTuple pos) {
    if (instance == nullptr) throw std::runtime_error("Attempting to access element of nongenerated Level!");
    return &tiles[(pos.y * width) + pos.x];
}

bool Level::outOfBounds(coordTuple pos) {
    return (pos.x < 0 or pos.y < 0 or pos.x >= width or pos.y >= height);
}


bool isBlocking(coordTuple pos) { // pos is x,y tuple
    std::scoped_lock lock(Level::getInstance()->fovmutex);

    //std::cout << "Checking to see if absolute x" << pos.x << "y" << pos.y << "Blocks light" << '\n';
    return Level::getInstance()->at({pos.x, pos.y})->blocks_light;
}


void setVisible(coordTuple pos) {

    std::scoped_lock lock(Level::getInstance()->fovmutex);
    auto tile = Level::getInstance()->at({pos.x, pos.y});
    tile->make_visible();
    Level::getInstance()->visible_tiles.insert(tile);
    Level::getInstance()->discovered_tiles.insert(tile);
}
