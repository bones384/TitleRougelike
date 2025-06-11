//
// Created by mkowa on 09.06.2025.
//

#include "levelgeneration.hpp"

bool doOverlap(Rect first, Rect other) {

    if(first.posx + first.width <= other.posx
    or other.posx + other.width <= first.posx
    or first.posy + first.height <= other.posy
    or other.posy + other.height <= first.posy)
        return false;

    return true;
}
