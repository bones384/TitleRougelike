//
// Created by mkowa on 03.06.2025.
//

#pragma once

#include <queue>
#include <map>
#include "level.hpp"
#include <unordered_set>
#include <optional>

// specialise std::hash so I can make a map of coordTuple without an extra object
template<>
struct std::hash<coordTuple> {
    std::size_t operator()(const coordTuple &v) const;
};

using route = std::deque<coordTuple>;

struct Node {

    coordTuple pos;

    std::optional<double> gCost;
    std::optional<double> hCost;
    std::optional<double> fCost;

    bool closed = false;

    coordTuple camefrom;

    Node();

    Node(Node const &other);

    inline bool operator==(const coordTuple &other) const;

    inline bool operator==(const Node &other) const;

    Node &operator=(const Node &other);

};

inline bool operator<(const Node &lhs, const Node &rhs);

std::vector<coordTuple> getNeighbours(coordTuple &pos);

int euclideanDistance(coordTuple &from, coordTuple &to); //(i) Optimised: (x1-x2)^2 + (y1-y2)^2
double realeuclideanDistance(coordTuple &from, coordTuple &to); //(i) sqrt((x1-x2)^2 + (y1-y2)^2)
int taxicabDistance(coordTuple &from, coordTuple &to);//(i) |x1-x2| + |y1-y2|
double chebyshevDistance(coordTuple &from,
                         coordTuple &to);//(i) max(|x1-x2|,|y1-y2|) <-- This is the most accurate for a 2d grid with diagonal movement that is as expensive as nondiagonal movement.
route astar_pathfind(coordTuple src, coordTuple dest,
                     std::function<double(coordTuple &, coordTuple &)> calculateDistance = chebyshevDistance);
