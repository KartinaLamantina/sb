#include "player.h"

namespace Players{

ShotStatus Player::Shot(Coordinate coord) {
    auto it = my_field_.find(coord);
    if (it == my_field_.end()) {
        return ShotStatus::MISS;
    }
    Cells::Cell& cell = it->second;
    if (cell.IsShot()) {
        return ShotStatus::REPEATED_HIT;
    }
    if (!cell.IsShip()) {
        cell.Shot();
        return ShotStatus::MISS;
    }
    Cells::Status result = cell.Shot();
    if (result == Cells::Status::DEAD) {
        --num_ships_;
        return ShotStatus::DEAD;
    }
    return ShotStatus::WOUNDED;
}

bool Player::AmILose(){
    /*for (const auto& ship : ships_) {
        if (ship.GetStatus() != Status::DEAD) {
            return false;
        }
    }
    return true;*/
    return num_ships_ == 0;
}

bool Player::AddShip(Coordinate start, Coordinate end){//обсудить алгоритм
    if (start.x != end.x && start.y != end.y) {
        return false;
    }
    uint8_t length = 0;
    if (start.x == end.x) {
        char y1 = std::min(start.y, end.y);
        char y2 = std::max(start.y, end.y);
        length = y2 - y1 + 1;
        for (char y = y1; y <= y2; ++y) {
            Coordinate c{start.x, y};
            if (my_field_.find(c) != my_field_.end() && my_field_[c].IsShip()) {
                return false;
            }
        }
        ships_.emplace_back(length, length, Cells::Status::INTACT);
        Cells::Ship* ship_ptr = &ships_.back();
        for (char y = y1; y <= y2; ++y) {
            Coordinate c{start.x, y};
            my_field_[c] = Cells::Cell(ship_ptr);
        }
    } else {
        uint8_t x1 = std::min(start.x, end.x);
        uint8_t x2 = std::max(start.x, end.x);
        length = x2 - x1 + 1;
        for (uint8_t x = x1; x <= x2; ++x) {
            Coordinate c{x, start.y};
            if (my_field_.find(c) != my_field_.end() &&
                my_field_[c].IsShip()) {
                return false;
            }
        }
        ships_.emplace_back(length, length, Cells::Status::INTACT);
        Cells::Ship* ship_ptr = &ships_.back();
        for (uint8_t x = x1; x <= x2; ++x) {
            Coordinate c{x, start.y};
            my_field_[c] = Cells::Cell(ship_ptr);
        }
    }
    ++num_ships_;
    return true;
}

}//namespace Players
