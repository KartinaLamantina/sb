#pragma once

namespace game_utility {

//Запрос на добавление к новой игре

//Запрос на повторное получения токена в уже существующей игре

//Ход

//Запрос текущего статуса

//Запрос окончания игры

enum class SessionStatusForPlayer{
    WaitingSecondPlayer,
    WaitingShips,
    YourMove,
    OpponentMove,
    YouWin,
    YouLoos
};

}//namespace game_utility