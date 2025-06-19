//
// Created by mkowa on 02.06.2025.
//
#pragma once
#include <cmath>
    struct coordTuple
    {
        int x; int y;
    public:
        coordTuple(int x, int y) : x(x), y(y){

        }
        inline bool operator==( const coordTuple& rhs) const { return x==rhs.x and y==rhs.y; }
        inline bool operator!=( const coordTuple& rhs) const { return !(*this == rhs); }
        inline coordTuple operator+ (const coordTuple &rhs) const  { coordTuple res(0, 0); res.x= x + rhs.x; res.y= y + rhs.y; return res; }
    };

enum class tile_types
{
    stair_up,stair_down,wall,door_ver,door_hor,brazier,surface
};
// enum for room type/different decorate functions per room?
struct Room {
    int posx, posy, width, height;
    bool isEntrance = 0;
    bool isExit = 0;
    Room(int x, int y, int w, int h) : posx(x), posy(y), width(w), height(h) {

    }

    int distanceTo(Room &other)
    {
        double mycenterx= posx+width/2.;
        double mycentery = posy+height/2.;
        double othercenterx = posx+width/2.;
        double othercentery = posy+height/2.;

        return std::max(std::ceil(std::abs(mycenterx - othercenterx) - ((width - other.width) / 2.)),
                        std::ceil(std::abs(mycentery - othercentery) - ((height - other.height) / 2.)));
    }
};
