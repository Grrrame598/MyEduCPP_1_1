#include "Player.h"
#include "Game.h"

namespace ApplesGame
{
	// Инициализация игрока
	void InitPlayer(Player& player, const Game& game)
	{
		// Установка начальной позиции, скорости и направления
		player.position = { SCREEN_WIDTH / 2.f, SCREEN_HEIGHT / 2.f };
		player.speed = INITIAL_SPEED;
		player.direction = PlayerDirection::Right;

		// Настройка спрайта игрока
		player.sprite.setTexture(game.playerTexture);
		SetSpriteSize(player.sprite, PLAYER_SIZE, PLAYER_SIZE);
		SetSpriteRelativeOrigin(player.sprite, 0.5f, 0.5f);
	}

	// Отрисовка игрока
	void DrawPlayer(Player& player, sf::RenderWindow& window)
	{
		player.sprite.setPosition(player.position.x, player.position.y);

		// Обработка направления движения
		switch (player.direction)
		{
		case PlayerDirection::Right:
		{
			player.sprite.setRotation(0.f);
			player.sprite.setScale(std::abs(player.sprite.getScale().x), player.sprite.getScale().y);
			break;
		}
		case PlayerDirection::Up:
		{
			player.sprite.setRotation(-90.f);
			player.sprite.setScale(std::abs(player.sprite.getScale().x), player.sprite.getScale().y);
			break;
		}
		case PlayerDirection::Left:
		{
			player.sprite.setRotation(0.f);
			player.sprite.setScale(-std::abs(player.sprite.getScale().x), player.sprite.getScale().y);
			break;
		}
		case PlayerDirection::Down:
		{
			player.sprite.setRotation(90.f);
			player.sprite.setScale(std::abs(player.sprite.getScale().x), player.sprite.getScale().y);
			break;
		}
		}

		window.draw(player.sprite);
	}
}