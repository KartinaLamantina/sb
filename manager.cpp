#include "manager.h"

namespace Manager{

namespace utility {
ShotStatus GetShotStatus(const Players::ShotStatus status){
    switch (status) {
    case Players::ShotStatus::DEAD:
        return ShotStatus::Dead;
    case Players::ShotStatus::MISS:
        return ShotStatus::Miss;
    case Players::ShotStatus::REPEATED_HIT:
        return ShotStatus::RepeatedShot;
    case Players::ShotStatus::WOUNDED:
        return ShotStatus::Wounded;
    default:
        return ShotStatus::UnknowmStatus;
    }
}

}//namespace utility



std::string SessionManager::AddSession(const std::string &player_name)
{
    std::unique_lock<std::shared_mutex> mut(mt_);
    std::string token = active_players_[player_name];
    if (!token.empty()) {
        return "";
    }
    for (auto& session: sessions_) {
        std::lock_guard guard(session.session_mt);
        if (session.session.GetStatus() == Sessions::SessionStatus::START) {
            token = session.session.AddPlayer();
            //добавить статус ожидание кораблей
            break;
        }
    }
    if (token.empty()) {
        //добавление новой сессии
        //SessionForManager session;
        //sessions_.push_back(std::move(session));
        sessions_.emplace_back();
        token = sessions_.back().session.AddPlayer();
    }
    active_players_[player_name] = token;
    return token;
}

ShotStatus SessionManager::Shot(const std::string &token, Players::Coordinate coord)
{
    std::shared_lock<std::shared_mutex> sh_lock(mt_);
    try {
        auto session = GetSessionByToken(token);
        std::lock_guard guard(session->session_mt);
        auto status = session->session.Shot(token, coord);
        return utility::GetShotStatus(status);
    } catch (...) {
        return ShotStatus::UnknownToken;
    }
}

SessionManager::session_it SessionManager::GetSessionByToken(std::string_view token)
{
    return maps_token_sessions_.at(token);
}


}//namespace Manager