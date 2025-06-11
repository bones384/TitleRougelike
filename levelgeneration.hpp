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

struct Rect {
    int posx, posy, width, height;

    Rect(int x, int y, int w, int h) : posx(x), posy(y), width(w), height(h) {

    }

    int distanceTo(Rect &other) {
        double mycenterx= posx+width/2.;
        double mycentery = posy+height/2.;
        double othercenterx = posx+width/2.;
        double othercentery = posy+height/2.;

        return std::max(std::ceil(std::abs(mycenterx - othercenterx) - ((width - other.width) / 2.)),
                        std::ceil(std::abs(mycentery - othercentery) - ((height - other.height) / 2.)));
    }
};
    bool doOverlap(Rect first, Rect other);
class Generator {
public:
    int numRoomTries;
    int extraConnectorChance = 20;
    int roomExtraSize = 3;
    int roomMinSize = 2;
    int windingPercent = 20;
    std::list<Rect> rooms;
    int *_regions;
    int current_region = -1;
    //int width = -1;
    //int height = -1;
    void startRegion() {
        current_region++;
    }
    void carve(coordTuple pos)
    {
        auto level = Level::getInstance();
        level->at(pos)->what='.';
        level->at(pos)->blocks_light=false;
        level->at(pos)->blocks_walking=false;
        level->at(pos)->generated = true;

        _regions[pos.y * level->width + pos.x] = current_region;
    }
    void addRooms() {
        std::uniform_int_distribution dist1(roomMinSize/2+1, 3 + roomExtraSize - 1);
        //
        auto level = Level::getInstance();
        for (int i = 0; i < numRoomTries ; i++) {
            int size = dist1(RNG::generator) * 2 + 1;
            std::uniform_int_distribution dist2(0, 1 + (size / 2) - 1);
            int rectangularity = dist2(RNG::generator) * 2;
            int width = size; int height = size;
            if (flipCoin()) {
                width += rectangularity;
            }
            else if (flipCoin()) height += rectangularity;

            std::uniform_int_distribution dist3(0, ((level->width - width) / 2) - 1);
            std::uniform_int_distribution dist4(0, ((level->height - height) / 2) - 1);

            int x = dist3(RNG::generator) * 2 + 1;
            int y = dist4(RNG::generator) * 2 + 1;

            Rect room(x, y, width, height);
            bool overlaps = false;
            for (auto &r: rooms) {
                if (doOverlap(room,r)) {//(room.distanceTo(r) <= 0) {
                    overlaps = true;
                    break;
                }
            }
            if (overlaps) continue;
            rooms.push_back(room);
            startRegion();
            for (int dy = 0; dy < height; dy++)
                for (int dx = 0; dx < width; dx++) {
                coordTuple ct(x+dx,y+dy);
                carve(ct);
                }
        }

    }
    bool canCarve(coordTuple pos, coordTuple dir)
    {
        auto level = Level::getInstance();
        //if(level->outOfBounds(pos)) return false;
        if(level->outOfBounds(pos+dir+dir+dir)) return false;
        return !level->at(pos+dir+dir)->generated;

    }
    void growMaze(coordTuple start)
    {
        std::list<coordTuple> cells;
        coordTuple lastDir(-2137,-2137);
        startRegion();
        carve(start);

        cells.push_back(start);
        while(!cells.empty())
        {
            auto cell = cells.back();
            std::unordered_set<coordTuple> unmadeCells;
            for(auto x : cardinal)
            {
                if(canCarve(cell,x)) unmadeCells.insert(x);
            }
            if(!unmadeCells.empty()) {
                coordTuple dir(0, 0);
                if (unmadeCells.contains(lastDir) && percentileRoll(windingPercent)) {
                    dir = lastDir;
                } else {
                    auto len = unmadeCells.size();
                    unmadeCells.insert({-5, -5});
                    auto it = unmadeCells.find({-5, -5});
                    it++;
                    if (it == unmadeCells.end()) it = unmadeCells.begin();
                    dir = *it;
                }
                carve(cell + dir);
                carve(cell + dir + dir);

                cells.push_back(cell+dir+dir);
                lastDir = dir;
            }
            else {
                cells.pop_back();
                lastDir={-5,-5};
            }

        }
    }
    void addJunction(coordTuple pos)
    {
        if(pos.y==6) {
            std::cout<<"a";
        }
        auto level = Level::getInstance();
        level->at(pos)->what='d';
        level->at(pos)->blocks_light=true;
        level->at(pos)->blocks_walking=false;
        level->at(pos)->generated = true;
        level->at(pos)->connector = true;
    }

    void merge(std::map<int,int> &map, int what, int with)
    {
        for(auto &[x,y] : map)
        {
            if(y==what) y=with;
        }
    }

    void removeDeadEnds()
    {
        bool done = false;
        auto level = Level::getInstance();

        while (!done) {
            done = true;
            for (int y = 1; y < level->height-1; y++)
                for (int x = 1; x < level->width-1; x++) {
                    coordTuple pos(x,y);
                if (!level->at(pos)->generated) continue;

                // If it only has one exit, it's a dead end.
                int exits = 0;
                for (auto &dir : cardinal) {
                    if (level->at(pos + dir)->generated) exits++;
                }

                if (exits > 1) continue;

                done = false;
                level->at(pos)->generated=false;
                level->at(pos)->what='#';
                level->at(pos)->blocks_light= true;
                level->at(pos)->blocks_walking= true;
            }
        }
    }
    void BFS(const std::map<int,std::set<int>>& graph, std::set<int> &visited)
    {
        std::queue<int> Q;
        visited.insert(0);
        Q.push(0);
        while(!Q.empty())
        {
            auto v = Q.back();
            Q.pop();
            for(auto &x : graph.at(v))
            {
                if(!visited.contains(x))
                {
                    visited.insert(x);
                    Q.push(x);
                }
            }
        }
    }
    void connectRegions()
    {
        // Find all of the tiles that can connect two (or more) _regions.
        std::unordered_map<coordTuple,std::set<int>> connectorRegions;
        auto level = Level::getInstance();
        for (int y = 1; y < level->height-1; y++)
            for (int x = 1; x < level->width-1; x++) {
                coordTuple pos = {x,y};
                if(level->at(pos)->generated) continue;
                std::set<int> regions;
                for(auto &dir : cardinal)
                {
                    auto posplusdir = pos + dir;
                    int region;
                    if(!level->outOfBounds(posplusdir)) region
                     = _regions[posplusdir.y*level->width+posplusdir.x];
                    else region = -1;
                    if(region!=-1) regions.insert(region);
                }
                if(regions.size()<2) continue;
                connectorRegions[pos]=regions;
            }
        auto ks = std::views::keys(connectorRegions);
        std::vector<coordTuple> connectors{ ks.begin(), ks.end() };
        std::map<int,int> merged;
        std::set<int> openRegions;
        std::map<int,std::set<int>> graph;

        for (int i = 0; i <= current_region; i++) {
            merged[i] = i;
            openRegions.insert(i);
            graph[i] = std::set<int>();
        }
        while(!connectors.empty())
        {
            auto where = RNG::randomSizeTBetweenInclusive((connectors.size()) - 1);
            auto connector = connectors[where];
            addJunction(connector);
// Check if done is:
// do breath first search, if graph is connected we dont need no more connections, maybe allow some with a small chance
            auto regions = connectorRegions[connector];
            auto dest = *regions.begin();

            for(auto &x : regions) //regions
            {
                for(auto &y : regions) //regions
                {
                     graph[x].insert(y);
                }
                //openRegions.erase(x);
            }
            // erase duplicate connectors
            auto sd = std::remove_if(connectors.begin(),connectors.end(),[&] (coordTuple pos) {
                if(connector.y==6 and pos.y == 6)
                {
                    std::cout<<"a";
                }

                if (euclideanDistance(connector, pos) <= 9) {
                    auto c = level->at(pos)->what;
                    return true;

                }
                {
                    if (connectorRegions[connector] == connectorRegions[pos]) {
                        if (percentileRoll(extraConnectorChance))
                        {
                            bool collides = false;
                            for(auto &dir : cardinal)
                            {
                                auto dirplus = pos + dir;
                                if(level->at(dirplus)->connector)
                                {
                                    collides = true;
                                    break;
                                }

                            }
                            if(!collides) addJunction(pos);
                        }
                        return true;
                    }
                }
                return false;
            });
            connectors.erase(sd,connectors.end());
            connectors.shrink_to_fit();
            // check if done
            std::set<int> visited;
            //...
            BFS(graph,visited);

            if(visited.size()==current_region-1) break;

            /*erase_if(connectors,[&] (coordTuple pos) {

                         if (euclideanDistance(connector, pos) <= 2) return true;
                         auto formerregions = connectorRegions[pos];
                         std::set<int> newRegions;
                         for(auto &r : formerregions)
                         {
                             newRegions.insert(merged[r]);
                         }
                         if(newRegions.size()>1) return false;
                         if(percentileRoll(extraConnectorChance)) addJunction(pos);
                         return true;
            });*/

        }
        //a
    }
    void generate() {

        auto level = Level::getInstance();
        if (level->width % 2 == 0 or level->height % 2 == 0) {
            throw std::runtime_error("Generated level must be odd-sized!");
        }
        _regions = new int[level->width * level->height];
        for (int y = 0; y < level->height; y++)
            for (int x = 0; x < level->width; x++) {
                level->at({x, y})->what = '#';
                level->at({x, y})->blocks_walking = true;
                level->at({x, y})->blocks_light = true;

                _regions[y*level->width+x] = -1;

            }
        addRooms();
        // Fill in all of the empty space with mazes.
        for (int y = 1; y < level->height; y+=2)
            for (int x = 1; x < level->width; x+=2) {

                if(level->at({x, y})->generated) continue;
                growMaze({x,y});

            }
        connectRegions();
        removeDeadEnds();
        // rooms for each dccorate yadda yadda yadda...
    }
};