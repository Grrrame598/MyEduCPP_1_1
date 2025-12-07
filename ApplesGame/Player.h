#pragma once
#include <SFML/Graphics.hpp>
#include "Constants.h"
#include "Math.h"

namespace ApplesGame
{
	// Направления движения игрока
	enum class PlayerDirection
	{
		Right = 0,
		Up,
		Left,
		Down
	};

	// Структура игрока
	struct Player
	{
		Position2D position;
		float speed = INITIAL_SPEED;
		PlayerDirection direction = PlayerDirection::Right;
		sf::Sprite sprite;
	};

	struct Game;

	// Инициализация игрока
	void InitPlayer(Player& player, const Game& game);
	// Отрисовка игрока
	void DrawPlayer(Player& player, sf::RenderWindow& window);
}