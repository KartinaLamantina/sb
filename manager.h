#pragma once
#include <mutex>
#include <shared_mutex>
#include<list>
#include <unordered_map>
#include <string>
//#include <thread>

#include "session.h"



namespace Manager {

enum class ShotStatus{
    UnknownToken,
    AnotherPlayerMoveNow,
    ExpectedShips,
    RepeatedShot,
    Miss,
    Wounded,
    Dead,
    UnknowmStatus
};

class SessionManager{
private:
    struct SessionForManager
    {
        std::mutex session_mt;
        Sessions::Session session;
    };
    using session_it = std::list<SessionForManager>::iterator;
public:
    SessionManager(){};
    std::string AddSession(const std::string& player_name);
    session_it GetSessionByToken(std::string_view token);
    ShotStatus Shot(const std::string& token, Players::Coordinate coord);
private:
    std::shared_mutex mt_;
    std::list<SessionForManager> sessions_;
    std::list<std::string> tokens_;
    std::unordered_map<std::string, std::string> active_players_;
    std::unordered_map<std::string_view, session_it> maps_token_sessions_;
};
}//namespace Manager
