#pragma once

namespace sf
{
	class Sprite;
}

namespace ApplesGame
{
	// Вектор в 2D пространстве
	struct Vector2D
	{
		float x = 0;
		float y = 0;
	};

	// Позиция в 2D пространстве
	typedef Vector2D Position2D;

	// Получение случайной позиции на экране
	Position2D GetRandomPositionInScreen(float screenWidth, float screenHeight);

	// Проверка столкновения прямоугольников
	bool IsRectanglesCollide(Position2D rect1Position, Vector2D rect1Size,
		Position2D rect2Position, Vector2D rect2Size);

	// Проверка столкновения кругов
	bool IsCirclesCollide(Position2D circle1Position, float circle1Radius,
		Position2D circle2Position, float circle2Radius);

	// Установка размера спрайта
	void SetSpriteSize(sf::Sprite& sprite, float desiredWidth, float desiredHeight);
	// Установка относительного начала координат спрайта
	void SetSpriteRelativeOrigin(sf::Sprite& sprite, float originX, float originY);
}