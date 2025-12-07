#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <ctime>
#include <iostream>
#include <windows.h>  
#include "Constants.h"
#include "Settings.h"
#include "Game.h"

int main()
{
	using namespace ApplesGame;
	
	// Инициализация генератора случайных чисел
	int seed = (int)time(nullptr);
	srand(seed);

	Game game;
	
	SwitchOnOff(game);

	// Создание окна
	sf::RenderWindow window(sf::VideoMode(SCREEN_WIDTH, SCREEN_HEIGHT), "Apples game!");
	window.setVisible(true);
	window.requestFocus();
	
	// Инициализация игры
	InitGame(game);

	// Инициализация таймера
	sf::Clock gameClock;
	float lastTime = gameClock.getElapsedTime().asSeconds();
	
	// Флаг для закрытия консоли после первого кадра
	bool consoleClosed = false;

	// Главный игровой цикл
	while (window.isOpen())
	{
		sf::sleep(sf::milliseconds(16));
		
		// Закрытие консоли после первого кадра (более надежно)
		if (!consoleClosed)
		{
			HWND hwnd = GetConsoleWindow();
			if (hwnd != NULL)
			{
				ShowWindow(hwnd, SW_HIDE);
				FreeConsole();  // Дополнительно отключаем консоль
			}
			consoleClosed = true;
		}

		// Вычисление времени между кадрами
		float currentTime = gameClock.getElapsedTime().asSeconds();
		float deltaTime = currentTime - lastTime;
		lastTime = currentTime;
		
		// Обработка событий
		sf::Event event;
		while (window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed)
			{
				window.close();
				break;
			}
			if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
			{
				window.close();
				break;
			}
		}

		// Обновление и отрисовка игры
		UpdateGame(game, deltaTime);

		window.clear();
		DrawGame(game, window);
		window.display();
	}

	// Освобождение ресурсов
	DeinializeGame(game);

	return 0;
}