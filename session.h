#pragma once

#include "player.h"
#include <string>
#include <random>


enum class SessionStatus{
    START = 0,
    GAME = 1,
    END = 2
};

class Session {
public:
    Session(): status_(SessionStatus::START) {}


    std::string AddPlayer();

    SessionStatus GetStatus(){
        return status_;
    }

    ShotStatus Shot(std::string token, Coordinate coord);


    bool AddShip(std::string token, Coordinate start, Coordinate end);
    std::unordered_map<Coordinate, Cell, CoordinateHash>* GetMyField(const std::string& token);

    std::unordered_map<Coordinate, bool, CoordinateHash>* GetOpponentField(const std::string& token);

    std::list<Ship>* GetShips(const std::string& token);

    uint8_t GetNumShips(const std::string& token);
private:

    std::string GenerateToken();
    Player* FindPlayer(const std::string& token);
    const Player* FindPlayer(const std::string& token) const;

private:
    std::unordered_map<std::string, Player> players_;
    std::string active_player_;
    SessionStatus status_;

    std::random_device random_device_;

    std::mt19937_64 generator_{
            [this] {
                std::uniform_int_distribution<std::mt19937_64::result_type> dist;
                return dist(random_device_);
            }()
        };

};
