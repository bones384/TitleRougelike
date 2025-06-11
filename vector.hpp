//
// Created by mkowa on 02.06.2025.
//

#pragma once

namespace sf
{
    struct Vector2i
    {
        int x; int y;
    public:
        Vector2i(int x, int y) : x(x), y(y){

        }
        inline bool operator==( const Vector2i& rhs) const { return x==rhs.x and y==rhs.y; }
        inline bool operator!=( const Vector2i& rhs) const { return !(*this == rhs); }
        inline Vector2i operator+ ( const Vector2i rhs) const  { Vector2i res(0,0); res.x=x+rhs.x; res.y=y+rhs.y; return res; }
    };
}

