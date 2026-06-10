#pragma once
#include <mutex>
#include <shared_mutex>
#include<list>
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

private:
    std::shared_mutex mt_;
    std::list<SessionForManager> sessions_;
};
}//namespace Manager
