//
// Created by mkowa on 03.06.2025.
//

#pragma once

#include <queue>
#include <map>
#include "level.hpp"
#include <unordered_set>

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
    coordTuple pos;

    int Gcost = INT_MAX;
    int Fcost = INT_MAX;

    coordTuple camefrom = {-1,-1};

    Node(coordTuple tile);
    Node();
    inline bool operator==(coordTuple &other) const;
    inline bool operator==(Node &other) const;

};

std::vector<Node> getNeighbours(Node &node);

int euclideanDistance(coordTuple &from, coordTuple &to);
int taxicabDistance(coordTuple &from, coordTuple &to);
route astar_pathfind(coordTuple src, coordTuple dest, std::function<int(coordTuple&,coordTuple&)> calculateDistance = taxicabDistance);
