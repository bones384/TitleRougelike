//
// Created by mkowa on 09.06.2025.
//

#pragma once

#include <ranges>
#include <list>
#include "level.hpp"
#include <random>
#include "coinflip.hpp"

#define DIR_NORTH coordTuple(0,-1)
#define DIR_EAST coordTuple(1,0)
#define DIR_SOUTH coordTuple(0,1)
#define DIR_WEST coordTuple(-1,0)


#include "astar.hpp"

#define DIR_NORTHEAST coordTuple(1,-1)
#define DIR_NORTHWEST coordTuple(-1,-1)
#define DIR_SOUTHEAST coordTuple(1,1)
#define DIR_SOUTHWEST coordTuple(-1,1)
static const std::list<coordTuple> cardinal = {DIR_NORTH, DIR_EAST, DIR_SOUTH, DIR_WEST};
static const std::list<coordTuple> diagonal = {DIR_NORTHEAST, DIR_SOUTHEAST, DIR_SOUTHWEST, DIR_NORTHWEST};


bool doOverlap(Room first, Room other);

class Generator {
public:
    int numRoomTries;
    int extraConnectorChance = 20;
    int roomExtraSize = 3;
    int roomMinSize = 2;
    int windingPercent = 20;

    int enemy_points = 10;
    int min_room_count = 3;

    std::vector<Room> rooms;
    int *_regions;
    int current_region = -1;

    //int width = -1;
    //int height = -1;
    void startRegion() {
        current_region++;
    }

    void carve(coordTuple pos);

    void addRooms();

    bool canCarve(coordTuple pos, coordTuple dir);

    void growMaze(coordTuple start);

    enum dir {
        horizontal, vertical
    };

    void addJunction(coordTuple pos, dir type);

    void merge(std::map<int, int> &map, int what, int with);

    void removeDeadEnds();

    void BFS(const std::map<int, std::set<int>> &graph, std::set<int> &visited);

    void connectRegions();

    std::vector<Room> generate();

    void makeEntrance(Room &r);

    void makeExit(Room &r);

};

