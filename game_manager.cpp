#include "game_manager.h"

namespace Game {

namespace Utility {

ShotStatus GetStatus(const Manager::ShotStatus& status){
    switch (status) {
    case Manager::ShotStatus::Dead:
        return ShotStatus::Dead;
    case Manager::ShotStatus::RepeatedShot:
        return ShotStatus::RepeatedShot;
    case Manager::ShotStatus::Miss:
        return ShotStatus::Miss;
    case Manager::ShotStatus::UnknownToken:
        return ShotStatus::UnknownToken;
    case Manager::ShotStatus::Wounded:
        return ShotStatus::Wounded;
    default:
        return ShotStatus::UnknowmStatus;
    }
}

}//namespace Utility

ShotStatus GameManager::Shot(const std::string &token, Players::Coordinate coord)
{
    return Utility::GetStatus(sessions_.Shot(token, coord));
}

}//namespace Game