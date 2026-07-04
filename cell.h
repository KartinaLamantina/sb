#pragma once

#include <cstdint>

namespace Cells {



enum class Status{
    INTACT = 0,
    WOUNDED = 1,
    DEAD = 2
};

class Ship{
public:
    Ship(uint8_t cl, uint8_t health, Status status)
        : class_(cl)
        , health_(health)
        , status_(status){}

    Status Shot(){
        if (health_ == 0) {
            return status_;
        }
        --health_;
        if (health_ == 0) {
             status_ = Status::DEAD;
        } else {
             status_ = Status::WOUNDED;
        }
        return status_;
    }

    uint8_t GetClass() const{
        return class_;
    }

    Status GetStatus() const{
        return status_;
    }
    uint8_t GetHealth() const{
        return health_;
    }

private:
    uint8_t class_;
    uint8_t health_;
    Status status_;
};


class Cell{
public:
    Cell()
        : ship_(nullptr)
        , is_shot_(false){}

    Cell(Ship* ship)
        : ship_(ship)
        , is_shot_(false){}

    bool IsShot() const {
        return is_shot_;
    }

    Ship* GetShip(){
        return ship_;
    }

    Status Shot();

    bool IsShip(){
        return ship_ != nullptr;
    }
private:
    Ship* ship_;
    bool is_shot_;

};

}//namespace Cells


