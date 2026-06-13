#include "manager.h"

namespace Manager{

std::string SessionManager::AddSession(const std::string &player_name)
{
    std::unique_lock<std::shared_mutex> mut(mt_);
    std::string token = active_players_[player_name];
    if (!token.empty()) {
        return "";
    }
    for (auto& session: sessions_) {
        std::lock_guard guard(session.session_mt);
        if (session.session.GetStatus() == SessionStatus::START) {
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

SessionManager::session_it SessionManager::GetSessionByToken(std::string_view token)
{
    return maps_token_sessions_.at(token);
}


}//namespace Manager