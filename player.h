#pragma once

#include <unordered_map>
#include <list>
#include "cell.h"

namespace Players{



struct Coordinate{
    uint8_t x;
    char y;

    bool operator==(const Coordinate& other) const {
        return x == other.x && y == other.y;
    }
};

struct CoordinateHash {
    std::size_t operator()(const Coordinate& c) const {
        return std::hash<int>()(c.x * 31 + c.y);
    }
};

enum class ShotStatus{
    MISS = 0,
    WOUNDED = 1,
    DEAD = 2,
    REPEATED_HIT = 3
};

class Player{
public:

    Player() : num_ships_(0) {}

    ShotStatus Shot(Coordinate coord);

    bool AmILose();

    bool AddShip(Coordinate start, Coordinate end);

    void AddMyShot(Coordinate coord, bool hit){
        opponent_field_[coord] = hit;
    }

    std::unordered_map<Coordinate, Cells::Cell, CoordinateHash>& GetMyField(){
        return my_field_;
    }

    std::unordered_map<Coordinate, bool, CoordinateHash>& GetOpponentField(){
        return opponent_field_;
    }

    std::list<Cells::Ship>& GetShips(){
        return ships_;
    }

    uint8_t GetNumShips(){
        return num_ships_;
    }

private:
    std::unordered_map<Coordinate, Cells::Cell, CoordinateHash> my_field_;
    std::unordered_map<Coordinate, bool, CoordinateHash> opponent_field_;
    std::list<Cells::Ship> ships_;
    uint8_t num_ships_;
};

}//namespace Players







