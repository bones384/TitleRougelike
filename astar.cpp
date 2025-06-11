//
// Created by mkowa on 09.06.2025.
//
#include "astar.hpp"

std::vector<Node> getNeighbours(Node &node) {
    auto pos = node.pos;
    auto level = Level::getInstance();

    std::vector<Node> neighbours;

    if(!level->outOfBounds(pos + coordTuple{-1,-1})) neighbours.emplace_back(pos + coordTuple{-1,-1});
    if(!level->outOfBounds(pos + coordTuple{0,-1})) neighbours.emplace_back(pos + coordTuple{0,-1});
    if(!level->outOfBounds(pos + coordTuple{1,-1})) neighbours.emplace_back(pos + coordTuple{1,-1});

    if(!level->outOfBounds(pos + coordTuple{-1,0})) neighbours.emplace_back(pos + coordTuple{-1,0});
    if(!level->outOfBounds(pos + coordTuple{1,0})) neighbours.emplace_back(pos + coordTuple{1,0});

    if(!level->outOfBounds(pos + coordTuple{-1,1})) neighbours.emplace_back(pos + coordTuple{-1,1});
    if(!level->outOfBounds(pos + coordTuple{0,1})) neighbours.emplace_back(pos + coordTuple{0,1});
    if(!level->outOfBounds(pos + coordTuple{1,1})) neighbours.emplace_back(pos + coordTuple{1,1});

    return neighbours;
}

route astar_pathfind(coordTuple src, coordTuple dest, std::function<int(coordTuple &, coordTuple &)> calculateDistance) {

    route final_path;

    if (src == dest) {
        final_path.push_back(src);
        return final_path;
    }

    auto level = Level::getInstance();

    auto width = level->width;
    auto height = level->height;

    auto cmp = [](const Node &a, const Node &b)
    {
        return a.Fcost<b.Fcost;
    };

    std::set<Node, decltype(cmp)> open;
    // std::set<Node, decltype(cmp)> closed;
    std::unordered_map<coordTuple,Node,coordHash> closed;


    std::function<bool(coordTuple&)> isBlocking = [] (coordTuple where) {
        return Level::getInstance()->at(where)->blocks_walking;
    };

    std::function<int(Node&)> calculateHCost = [&dest, &calculateDistance] (Node& node) {
        return calculateDistance(node.pos,dest);
    };



    auto startnode = Node(src);
    // gScore[startnode.pos] = 0;
    startnode.Gcost=0;
    startnode.camefrom = src;
    startnode.Fcost=calculateDistance(dest,startnode.pos) + startnode.Gcost;
    open.insert(startnode);
    Node current;
    while(!open.empty())
    {
        current = *open.begin();
        open.erase(current);
        closed[current.pos] = current;
        if(current == dest) break;
        auto neighbours = getNeighbours(current);
        for(auto &neighbour : neighbours)
        {

            if(isBlocking(neighbour.pos) or closed.contains(neighbour.pos))
            {
                continue;
            }

            std::function<void(Node&)> updateNode = [&dest, &calculateDistance, &current] (Node& node) {
                node.Gcost = current.Gcost + calculateDistance(current.pos,node.pos);
                node.Fcost = node.Gcost + calculateDistance(dest,node.pos);
                node.camefrom=current.pos;
            };

            if(!open.contains(neighbour) ) // or new path is shoret...
            {
                updateNode(neighbour);
                // add neighbour to open if not in it alrady
                open.insert(neighbour);
            }
            else
            {
                auto new_path_gcost = calculateDistance(current.pos,neighbour.pos) + current.Gcost;
                auto contained = open.extract(neighbour).value();
                if(new_path_gcost<contained.Gcost)
                {
                    open.erase(contained);
                    updateNode(neighbour);
                    open.insert(neighbour);
                }


            }


        }

    }
    if(current!=dest)
    {
        // No path!
        return final_path;
    }
    // path!
    do {
        final_path.push_back(current.pos);
        current = closed[current.camefrom];
    } while (current!=src);
    return final_path;
}

int euclideanDistance(coordTuple &from, coordTuple &to) {
    return (from.x-to.x)*(from.x-to.x)+(from.y-to.y)*(from.y-to.y);
}
int taxicabDistance(coordTuple &from, coordTuple &to) {
    return std::abs(from.x-to.x)+std::abs(from.y-to.y);

}
bool Node::operator==(coordTuple &other) const {
    return pos==other;
}

bool Node::operator==(Node &other) const {
    return pos==other.pos;
}

Node::Node(coordTuple tile) : pos(tile)
{

}

Node::Node() : pos(-1,-1)
{

}

std::size_t coordHash::operator()(const coordTuple &v) const {
    return std::hash<int>()(v.x) ^ std::hash<int>()(v.y) << 1;
    //return std::hash<T1>{}(v.first) ^ hash<T2>{}(v.second) << 1;    //same as above
}
std::size_t std::hash<sf::Vector2i>::operator()(const coordTuple &v) const {
    return std::hash<int>()(v.x) ^ std::hash<int>()(v.y) << 1;
}