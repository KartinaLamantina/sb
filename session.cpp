#include "session.h"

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

Player* Session::FindPlayer(const std::string& token) {
    auto it = players_.find(token);
    if (it == players_.end()) {
        return nullptr;
    }
    return &it->second;
}

const Player* Session::FindPlayer(const std::string& token) const {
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
    players_.emplace(token, Player());
    if (players_.size() == 1) {
        active_player_ = token;
        status_ = SessionStatus::START;
    }
    else if (players_.size() == 2) {
        status_ = SessionStatus::GAME;
    }
    return token;
}


ShotStatus Session::Shot(std::string token, Coordinate coord){
    if (status_ != SessionStatus::GAME) {
        return ShotStatus::MISS;
    }
    if (token != active_player_) {
        return ShotStatus::MISS;
    }
    std::string enemy_token;
    for (const auto& p : players_) {
        if (p.first != token) {
            enemy_token = p.first;
            break;
        }
    }
    Player* enemy = FindPlayer(enemy_token);
    if (!enemy) {
        return ShotStatus::MISS;
    }
    ShotStatus result = enemy->Shot(coord);
    bool hit = (result == ShotStatus::WOUNDED || result == ShotStatus::DEAD);
    Player* attacker = FindPlayer(token);
    if (!attacker) return ShotStatus::MISS;

    attacker->AddMyShot(coord, hit);
    if (result == ShotStatus::MISS) {
        active_player_ = enemy_token;
    }
    if (enemy->AmILose()) {
        status_ = SessionStatus::END;
    }
    return result;
}


bool Session::AddShip(std::string token, Coordinate start, Coordinate end){
    auto it = players_.find(token);
    if (it == players_.end()) {
        return false;
    }
    return it->second.AddShip(start, end);
}

std::unordered_map<Coordinate, Cell, CoordinateHash>* Session::GetMyField(const std::string& token) {
    Player* player = FindPlayer(token);
    if (!player) {
        return nullptr;
    }
    return &player->GetMyField();
}

std::unordered_map<Coordinate, bool, CoordinateHash>* Session::GetOpponentField(const std::string& token){
    auto* player = FindPlayer(token);
    if (!player) return nullptr;
    return &player->GetOpponentField();
}

std::list<Ship>* Session::GetShips(const std::string& token){
    auto* player = FindPlayer(token);
    if (!player) return nullptr;
    return &player->GetShips();
}

uint8_t Session::GetNumShips(const std::string& token){
    Player* player = FindPlayer(token);
        if (!player) return 0;
        return player->GetNumShips();
}
