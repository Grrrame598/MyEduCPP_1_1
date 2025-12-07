#pragma once
#include <SFML/Graphics.hpp>
#include "Constants.h"
#include "Math.h"

namespace ApplesGame
{
	struct Game;
	
	// Структура яблока
	struct Apple
	{
		Position2D position;
		bool isActive = true;
		sf::Sprite sprite;
	};

	// Инициализация яблока
	void InitApple(Apple& apple, const Game& game);
	// Отрисовка яблока
	void DrawApple(Apple& apple, sf::RenderWindow& window);
}