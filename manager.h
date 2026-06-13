#pragma once
#include <mutex>
#include <shared_mutex>
#include<list>
#include <unordered_map>
//#include <thread>

#include "session.h"



namespace Manager {
class SessionManager{
private:
    struct SessionForManager
    {
        std::mutex session_mt;
        Session session;
    };
public:
    SessionManager(){};
    std::string AddSession(const std::string& player_name);
private:
    std::shared_mutex mt_;
    std::list<SessionForManager> sessions_;
    std::unordered_map<std::string, std::string> active_players_;
};
}//namespace Manager
