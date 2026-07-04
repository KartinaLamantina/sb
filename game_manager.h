#pragma once

#include "manager.h"

namespace Game {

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

class GameManager{
public:
    GameManager(Manager::SessionManager& sessions): sessions_(sessions){}
    ShotStatus Shot(const std::string& token, Players::Coordinate coord);

private:
    Manager::SessionManager& sessions_;
};

}//namespace Game