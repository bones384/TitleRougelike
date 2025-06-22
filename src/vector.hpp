//
// Created by mkowa on 02.06.2025.
//
#pragma once

#include <cmath>
#include <SFML/System/Vector2.hpp>
#include "constants.hpp"
#include <concepts>

template<typename T>
concept arithmetic = std::is_arithmetic_v<T>;

template<arithmetic T>
struct vector {
    T x;
    T y;
public:
    operator sf::Vector2i() const { return {x, y}; }

    vector(int x, int y) : x(x), y(y) {

    }

    inline bool operator==(const vector &rhs) const { return x == rhs.x and y == rhs.y; }

    inline bool operator!=(const vector &rhs) const { return !(*this == rhs); }

    inline vector operator+(const vector &rhs) const {
        vector res(0, 0);
        res.x = x + rhs.x;
        res.y = y + rhs.y;
        return res;
    }
};

typedef vector<int> coordTuple;
enum class tile_types : int {
    stair_up = TEXTURE_STAIR_UP,
    stair_down = TEXTURE_STAIR_DOWN,
    wall = TEXTURE_WALL,
    door_ver = TEXTURE_DOOR_VERT,
    door_hor = TEXTURE_DOOR_HOR,
    brazier = TEXTURE_SCONCE,
    surface = TEXTURE_FLOOR
};

// enum for room type/different decorate functions per room?
struct Room {
    int posx, posy, width, height;
    bool isEntrance = false;
    bool isExit = false;

    Room(int x, int y, int w, int h) : posx(x), posy(y), width(w), height(h) {

    }

    int distanceTo(Room &other) {
        double mycenterx = posx + width / 2.;
        double mycentery = posy + height / 2.;
        double othercenterx = posx + width / 2.;
        double othercentery = posy + height / 2.;

        return std::max(std::ceil(std::abs(mycenterx - othercenterx) - ((width - other.width) / 2.)),
                        std::ceil(std::abs(mycentery - othercentery) - ((height - other.height) / 2.)));
    }
};
