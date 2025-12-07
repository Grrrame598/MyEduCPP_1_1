#pragma once
#include <SFML/Graphics.hpp>
#include "Constants.h"
#include "Math.h"

namespace ApplesGame
{
	struct Game;

	// Структура камня
	struct Stone
	{
		Position2D position;
		sf::Sprite sprite;
	};

	// Инициализация камня
	void InitStone(Stone& stone, const Game& game);
	// Отрисовка камня
	void DrawStone(Stone& stone, sf::RenderWindow& window);
}