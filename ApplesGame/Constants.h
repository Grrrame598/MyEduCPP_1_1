#pragma once
#include <string>
#include <random>
#include <iterator>
namespace ApplesGame
{
	const std::string RESOURCES_PATH = "Resources/";
	const int SCREEN_WIDTH = 800;
	const int SCREEN_HEIGHT = 600;
	const float INITIAL_SPEED = 100.f;
	const float PLAYER_SIZE = 20.f;
	const float ACCELERATION = 20.f;
	const float APPLE_SIZE = 20.f;
	const int NUM_STONES = 5;
	const float STONES_SIZE = 20.f;
	const int MAX_HIGH_SCORES = 10;

	const std::string RIVAL_PLAYERS_NAME[15] = {"Anna", "Mark", "Lucas", "Sofia", "Elena", "David", "Maria", "James", "Laura", "Daniel", "Olga", "Victor", "Irina", "Leon", "Nina"};

	constexpr int NUM_APPLES_OPTIONS[3] = { 20, 30, 40 };
	
	extern int randomIndex;
	extern int NUM_APPLES;
}