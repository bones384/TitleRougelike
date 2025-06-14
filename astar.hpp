//
// Created by mkowa on 03.06.2025.
//

#pragma once

#include <queue>
#include <map>
#include "level.hpp"
#include <unordered_set>
#include <optional>

struct coordHash
{
    std::size_t operator() (const coordTuple &v) const;
};

template <>
struct std::hash<sf::Vector2i>
{
    std::size_t operator()(const coordTuple & v) const;
};



using route = std::deque<coordTuple>;

struct Node
{
    std::mutex nodelock;

    coordTuple pos;

    std::optional<double> gCost;
    std::optional<double> hCost;
    std::optional<double> fCost;

    bool closed = false;

    coordTuple camefrom;

    //Node(coordTuple tile);
    Node();
    Node(Node const &other);
    inline bool operator==(coordTuple &other) const;
    inline bool operator==(Node &other) const;
    Node& operator=(const Node &other);

};
inline bool operator<(const Node& lhs, const Node& rhs);
std::vector<coordTuple> getNeighbours(coordTuple &pos);

int euclideanDistance(coordTuple &from, coordTuple &to);
double realeuclideanDistance(coordTuple &from, coordTuple &to);
int taxicabDistance(coordTuple &from, coordTuple &to);
double chebyshevDistance(coordTuple &from, coordTuple &to);
route astar_pathfind(coordTuple src, coordTuple dest, std::function<double(coordTuple&,coordTuple&)> calculateDistance = chebyshevDistance);
