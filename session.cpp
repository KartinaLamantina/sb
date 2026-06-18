#include "session.h"

namespace Sessions {

std::string Session::GenerateToken() {
    static constexpr char hex[] = "0123456789abcdef";
    std::uniform_int_distribution<int> dist(0, 15);
    std::string token;
    token.reserve(32);
    for (int i = 0; i < 32; ++i) {
        token.push_back(hex[dist(generator_)]);
    }
    return token;
}

Players::Player* Session::FindPlayer(const std::string& token) {
    auto it = players_.find(token);
    if (it == players_.end()) {
        return nullptr;
    }
    return &it->second;
}

const Players::Player* Session::FindPlayer(const std::string& token) const {
    auto it = players_.find(token);
    if (it == players_.end()) {
        return nullptr;
    }
    return &it->second;
}

std::string Session::AddPlayer() {
    if (players_.size() >= 2) {
        return {};
    }
    std::string token = GenerateToken();
    players_.emplace(token, Players::Player());
    if (players_.size() == 1) {
        active_player_ = token;
        status_ = SessionStatus::START;
    }
    else if (players_.size() == 2) {
        status_ = SessionStatus::GAME;
    }
    return token;
}


Players::ShotStatus Session::Shot(std::string token, Players::Coordinate coord){
    if (status_ != SessionStatus::GAME) {
        return Players::ShotStatus::MISS;
    }
    if (token != active_player_) {
        return Players::ShotStatus::MISS;
    }
    std::string enemy_token;
    for (const auto& p : players_) {
        if (p.first != token) {
            enemy_token = p.first;
            break;
        }
    }
    Players::Player* enemy = FindPlayer(enemy_token);
    if (!enemy) {
        return Players::ShotStatus::MISS;
    }
    Players::ShotStatus result = enemy->Shot(coord);
    bool hit = (result == Players::ShotStatus::WOUNDED || result == Players::ShotStatus::DEAD);
    Players::Player* attacker = FindPlayer(token);
    if (!attacker) return Players::ShotStatus::MISS;

    attacker->AddMyShot(coord, hit);
    if (result == Players::ShotStatus::MISS) {
        active_player_ = enemy_token;
    }
    if (enemy->AmILose()) {
        status_ = SessionStatus::END;
    }
    return result;
}


bool Session::AddShip(std::string token, Players::Coordinate start, Players::Coordinate end){
    auto it = players_.find(token);
    if (it == players_.end()) {
        return false;
    }
    return it->second.AddShip(start, end);
}

std::unordered_map<Players::Coordinate, Cells::Cell, Players::CoordinateHash>* Session::GetMyField(const std::string& token) {
    Players::Player* player = FindPlayer(token);
    if (!player) {
        return nullptr;
    }
    return &player->GetMyField();
}

std::unordered_map<Players::Coordinate, bool, Players::CoordinateHash>* Session::GetOpponentField(const std::string& token){
    auto* player = FindPlayer(token);
    if (!player) return nullptr;
    return &player->GetOpponentField();
}

std::list<Cells::Ship>* Session::GetShips(const std::string& token){
    auto* player = FindPlayer(token);
    if (!player) return nullptr;
    return &player->GetShips();
}

uint8_t Session::GetNumShips(const std::string& token){
    Players::Player* player = FindPlayer(token);
        if (!player) return 0;
        return player->GetNumShips();
}

}//namespace Sessions