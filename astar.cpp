//
// Created by mkowa on 09.06.2025.
//
#include <cfloat>
#include <algorithm>
#include "astar.hpp"


std::vector<coordTuple> getNeighbours(coordTuple &pos) {
    auto level = Level::getInstance();

    std::vector<coordTuple> neighbours;

    if (!level->outOfBounds(pos + coordTuple{-1, -1})) neighbours.emplace_back(pos + coordTuple{-1, -1});
    if (!level->outOfBounds(pos + coordTuple{0, -1})) neighbours.emplace_back(pos + coordTuple{0, -1});
    if (!level->outOfBounds(pos + coordTuple{1, -1})) neighbours.emplace_back(pos + coordTuple{1, -1});

    if (!level->outOfBounds(pos + coordTuple{-1, 0})) neighbours.emplace_back(pos + coordTuple{-1, 0});
    if (!level->outOfBounds(pos + coordTuple{1, 0})) neighbours.emplace_back(pos + coordTuple{1, 0});

    if (!level->outOfBounds(pos + coordTuple{-1, 1})) neighbours.emplace_back(pos + coordTuple{-1, 1});
    if (!level->outOfBounds(pos + coordTuple{0, 1})) neighbours.emplace_back(pos + coordTuple{0, 1});
    if (!level->outOfBounds(pos + coordTuple{1, 1})) neighbours.emplace_back(pos + coordTuple{1, 1});

    return neighbours;
}

template<typename T>
class safeVector {
private:
    std::mutex data_lock;
    std::vector<T> *data;
public:
    template<class... Args>
    void emplace_back(Args &&... args) {
        std::scoped_lock lock(data_lock);
        data->emplace_back(args...);
    }

    void erase(std::vector<T>::iterator position) {
        std::scoped_lock lock(data_lock);
        data->erase(position);
    }

    bool empty() {
        return data->empty();
    }

    safeVector(std::vector<T> &dat) {
        data = &dat;
    }
};

route
astar_pathfind(coordTuple src, coordTuple dest, std::function<double(coordTuple &, coordTuple &)> calculateDistance) {

    route final_path;

    std::function<bool(coordTuple &)> isBlocking = [](coordTuple where) {
        return Level::getInstance()->at(where)->blocks_walking;
    };

    if (src == dest ) {
        final_path.push_back(dest);
        return final_path;
    }

    auto level = Level::getInstance();

    Node *allMap;
    auto levelwidth = level->width;
    auto levelheight = level->height;
    allMap = new Node[levelwidth * level->height];

    for (int y = 1; y < levelheight - 1; y++) {
        for (int x = 1; x < levelwidth - 1; x++) {
            //allMap[y*levelwidth+x].camefrom = {-1,-1};
            allMap[y * levelwidth + x].pos = {x, y};
            allMap[y * levelwidth + x].closed = false;
        }
    }


    std::function<route()> makePath = [&allMap, &dest, &levelwidth]() {
        route final_route;
        coordTuple pos = dest;
        while (!(allMap[pos.y * levelwidth + pos.x].camefrom == pos)) {
            final_route.push_back(pos);
            pos = allMap[pos.y * levelwidth + pos.x].camefrom;
        }
        return final_route;

    };

    //Initialize our starting list
    int x = src.x;
    int y = src.y;
    allMap[y * levelwidth + x].fCost = 0.0;
    allMap[y * levelwidth + x].gCost = 0.0;
    allMap[y * levelwidth + x].hCost = 0.0;
    allMap[y * levelwidth + x].camefrom = {x, y};

    std::vector<Node> openList;
    safeVector<Node> openList_for_threads(openList);
    openList.emplace_back(allMap[y * levelwidth + x]);
    bool destinationFound = false;

    while (!openList.empty()) {
        auto nodeit = std::ranges::min_element(openList, std::ranges::less{}, &Node::fCost);
        auto node = *nodeit;
        openList.erase(nodeit);
        auto nodeindex = node.pos.y * levelwidth + node.pos.x;
        allMap[nodeindex].closed = true;

        std::vector<std::thread> threads;
        threads.reserve(8);

        for (auto &n: getNeighbours(node.pos)) {
            auto neighbourfunc = [&levelwidth, &levelheight, &isBlocking, &dest, &allMap, &node, &calculateDistance, &openList_for_threads, &destinationFound](
                    coordTuple n) {
                auto neighbourindex = n.y * levelwidth + n.x;
                double gNew, hNew, fNew;
                if (!isBlocking(n) || n==dest) {
                    if (n == dest) {
                        allMap[neighbourindex].camefrom = node.pos;
                        destinationFound = true;
                    } else if (!allMap[neighbourindex].closed) {
                        gNew = node.gCost.value() + 1.0;
                        hNew = calculateDistance(n, dest);
                        fNew = gNew + hNew;
                        if (!allMap[neighbourindex].fCost.has_value() || allMap[neighbourindex].fCost > fNew) {
                            allMap[neighbourindex].fCost = fNew;
                            allMap[neighbourindex].gCost = gNew;
                            allMap[neighbourindex].hCost = hNew;
                            allMap[neighbourindex].camefrom = node.pos;
                            openList_for_threads.emplace_back(allMap[neighbourindex]);
                        }
                    }
                }
            };
            threads.emplace_back(neighbourfunc, n);
        }
       for (auto &thr : threads) {
           if(thr.joinable()) thr.join();
       }
        if (destinationFound) return makePath();
        threads.clear();
    }

    return final_path;


}


int euclideanDistance(coordTuple &from, coordTuple &to) {
    return (from.x - to.x) * (from.x - to.x) + (from.y - to.y) * (from.y - to.y);
}

double realeuclideanDistance(coordTuple &from, coordTuple &to) {
    return sqrt((from.x - to.x) * (from.x - to.x) + (from.y - to.y) * (from.y - to.y));
}

int taxicabDistance(coordTuple &from, coordTuple &to) {
    return std::abs(from.x - to.x) + std::abs(from.y - to.y);

}

double chebyshevDistance(coordTuple &from, coordTuple &to) {
    return std::max(abs(from.x - to.x), abs(from.y - to.y));
}

bool operator<(const Node &lhs, const Node &rhs) {//We need to overload "<" to put our struct into a set
    return lhs.fCost < rhs.fCost;
}

bool Node::operator==(coordTuple &other) const {
    return pos == other;
}

bool Node::operator==(Node &other) const {
    return pos == other.pos;
}

//Node::Node(coordTuple tile) : pos(tile), camefrom(-1,-1)
//{
//
//}

Node::Node() : pos(-1, -1), camefrom(-1, -1) {

}

Node::Node(const Node &other) : camefrom(other.camefrom), pos(other.pos), gCost(other.gCost), fCost(other.fCost),
                                hCost(other.hCost), closed(other.closed) {
}

Node &Node::operator=(const Node &other) {
    if (this != &other) {
        camefrom = other.camefrom;
        pos = other.pos;
        gCost = other.gCost;
        fCost = other.fCost;
        hCost = other.hCost;
        closed = other.closed;
    }
    return *this;
}


std::size_t coordHash::operator()(const coordTuple &v) const {
    return std::hash<int>()(v.x) ^ std::hash<int>()(v.y) << 1;
    //return std::hash<T1>{}(v.first) ^ hash<T2>{}(v.second) << 1;    //same as above
}

std::size_t std::hash<coordTuple>::operator()(const coordTuple &v) const {
    return std::hash<int>()(v.x) ^ std::hash<int>()(v.y) << 1;
}