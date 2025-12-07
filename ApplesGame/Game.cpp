#include <cassert>
#include <iostream>
#include <random>
#include "Game.h"
#include "UI.h"
#include "HighScores.h"

namespace ApplesGame
{
	// Получение случайного числа
	int GetRandomNum(int max)
	{
		static std::random_device rd;
		static std::mt19937 gen(rd());
		int randomNum = gen() % max;
		return randomNum;
	}
	
	int randomIndex = GetRandomNum(static_cast<int>(std::size(NUM_APPLES_OPTIONS)));
	int NUM_APPLES = NUM_APPLES_OPTIONS[randomIndex];
	
	// Применение ускорения к игроку
	void ApplyAcceleration(Game& game)
	{
		if (game.gameMode & static_cast<uint32_t>(GameSettingsBits::IsGameWithAcceleration))
		{
			game.player.speed += ACCELERATION;
		}
	}
	
	// Обработка бесконечного режима яблок
	void GameOnOffInfinit(Game& game, Apple& apple)
	{
		if (game.gameMode & static_cast<uint32_t>(GameSettingsBits::IsGameInfinite))
		{
			apple.position = GetRandomPositionInScreen(SCREEN_WIDTH, SCREEN_HEIGHT);
		}
		else
		{
			apple.isActive = false;
		}
	}

	// Перезапуск игры
	void RestartGame(Game& game)
	{
		// Выбор случайного количества яблок
		randomIndex = GetRandomNum(static_cast<int>(std::size(NUM_APPLES_OPTIONS)));
		NUM_APPLES = NUM_APPLES_OPTIONS[randomIndex];
		
		game.apples.resize(NUM_APPLES);
		
		// Инициализация игрока и объектов
		InitPlayer(game.player, game);

		for (int i = 0; i < NUM_APPLES; ++i)
		{
			InitApple(game.apples[i], game);
			game.apples[i].isActive = true;
		}

		for (int i = 0; i < NUM_STONES; ++i)
		{
			InitStone(game.stones[i], game);
		}

		// Сброс состояния игры
		game.numEatenApples = 0;
		game.gameOver = false;
	}

	// Инициализация игры
	void InitGame(Game& game)
	{
		// Загрузка текстур и шрифтов
		game.playerTexture.loadFromFile(RESOURCES_PATH + "Player.png");
		game.appleTexture.loadFromFile(RESOURCES_PATH + "Apple.png");
		game.stoneTexture.loadFromFile(RESOURCES_PATH + "Stone.png");
		game.font.loadFromFile(RESOURCES_PATH + "Fonts/Roboto-Regular.ttf");

		// Загрузка звуков
		game.appleEatSoundBuffer.loadFromFile(RESOURCES_PATH + "AppleEat.wav");
		game.deathSoundBuffer.loadFromFile(RESOURCES_PATH + "Death.wav");
		game.appleEatSound.setBuffer(game.appleEatSoundBuffer);
		game.deathSound.setBuffer(game.deathSoundBuffer);

		InitUI(game.uiState, game.font);
		game.apples.resize(NUM_APPLES);
		
		// Инициализация вектора камней с резервированием памяти
		game.stones.reserve(NUM_STONES + 3);
		game.stones.resize(NUM_STONES);
		
		RestartGame(game);
	}

	// Обновление состояния игры
	void UpdateGame(Game& game, float deltaTime)
	{
		if (!game.gameOver)
		{
			// Обработка ввода направления движения
			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
			{
				game.player.direction = PlayerDirection::Right;
			}
			else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
			{
				game.player.direction = PlayerDirection::Up;
			}
			else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
			{
				game.player.direction = PlayerDirection::Left;
			}
			else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
			{
				game.player.direction = PlayerDirection::Down;
			}

			// Обновление позиции игрока
			switch (game.player.direction)
			{
			case PlayerDirection::Right:
			{
				game.player.position.x += game.player.speed * deltaTime;
				break;
			}
			case PlayerDirection::Up:
			{
				game.player.position.y -= game.player.speed * deltaTime;
				break;
			}
			case PlayerDirection::Left:
			{
				game.player.position.x -= game.player.speed * deltaTime;
				break;
			}
			case PlayerDirection::Down:
			{
				game.player.position.y += game.player.speed * deltaTime;
				break;
			}
			}

			// Проверка столкновения с яблоками
			for (int i = 0; i < NUM_APPLES; ++i)
			{
				if (!game.apples[i].isActive)
					continue;

				if (IsCirclesCollide(game.player.position, PLAYER_SIZE / 2.f,
					game.apples[i].position, APPLE_SIZE / 2.f))
				{
					GameOnOffInfinit(game, game.apples[i]);        
					ApplyAcceleration(game);					
					++game.numEatenApples;
					game.appleEatSound.play();
				}
			}

			// Проверка завершения игры (все яблоки съедены)
			if (!(game.gameMode & static_cast<uint32_t>(GameSettingsBits::IsGameInfinite)))
			{
				int countEaten = 0;
				for (int i = 0; i < NUM_APPLES; ++i)
				{
					if (!game.apples[i].isActive)
					{
						++countEaten;
					}
				}
				if (countEaten == NUM_APPLES)
				{
					game.gameOver = true;
					GenerateHighScoresTable(game);
					SortHighScoresTable();
				}
			}

			// Проверка столкновения с камнями
			for (int i = 0; i < NUM_STONES; ++i)
			{
				if (IsRectanglesCollide(game.player.position, { PLAYER_SIZE, PLAYER_SIZE },
					game.stones[i].position, { STONES_SIZE, STONES_SIZE }))
				{
					game.gameOver = true;
					game.deathSound.play();
					GenerateHighScoresTable(game);
					SortHighScoresTable();
				}
			}

			// Проверка выхода за границы экрана
			if (game.player.position.x - PLAYER_SIZE / 2.f < 0.f || game.player.position.x + PLAYER_SIZE / 2.f > SCREEN_WIDTH ||
				game.player.position.y - PLAYER_SIZE / 2.f < 0.f || game.player.position.y + PLAYER_SIZE / 2.f > SCREEN_HEIGHT)
			{
				game.gameOver = true;
				game.deathSound.play();
				GenerateHighScoresTable(game);
				SortHighScoresTable();
			}
		}
		else
		{
			// Перезапуск игры после окончания
			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space))
			{
				RestartGame(game);
			}
		}
		UpdateUI(game.uiState, game, deltaTime);
	}

	// Отрисовка игры
	void DrawGame(Game& game, sf::RenderWindow& window)
	{
		DrawPlayer(game.player, window);
		// Отрисовка яблок
		for (int i = 0; i < NUM_APPLES; ++i)
		{
			if (game.apples[i].isActive)
			{
				game.apples[i].sprite.setPosition(game.apples[i].position.x, game.apples[i].position.y);
				window.draw(game.apples[i].sprite);
			}
		}

		// Отрисовка камней
		for (int i = 0; i < NUM_STONES; ++i)
		{
			game.stones[i].sprite.setPosition(game.stones[i].position.x, game.stones[i].position.y);
			window.draw(game.stones[i].sprite);
		}
		DrawUI(game.uiState, window);
		if (game.gameOver)
		{
			DrawScoresTable(game.uiState, window);
		}
	}

	// Освобождение ресурсов игры
	void DeinializeGame(Game& game)
	{
	}
}