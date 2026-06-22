cmake_minimum_required(VERSION 3.11)

project(Ship_Battle CXX)
set(CMAKE_CXX_STANDARD 20)


add_executable(ship_battle main.cpp
		session.cpp
		session.h
		player.cpp
		player.h
		cell.h
		cell.cpp
		manager.h
		manager.cpp
		start_game_manager.h
		start_game_manager.cpp
		game_manager.h
		game_manager.cpp
		game.h
		game.cpp
		game_utility.h)