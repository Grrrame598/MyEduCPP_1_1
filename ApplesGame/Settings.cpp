#include "Settings.h"
#include "Game.h"
#include <iostream>
#include <limits>
#include <string>

namespace ApplesGame
{
	// Настройка игровых режимов
	void SwitchOnOff(Game& game)
	{
		std::cout << "=== Settings Configuration Started ===" << std::endl;
		int OnOff = -1;
		
		// Настройка бесконечного режима яблок
		while (true)
		{
			std::cout << "switch on / off Infinite Apples Mode (keys 1 or 0)" << std::endl;
			std::string input;
			std::getline(std::cin, input);
			
			// Валидация ввода
			if (input.length() != 1 || (input[0] != '0' && input[0] != '1'))
			{
				std::cout << "Incorrect keys! Please enter only 0 or 1." << std::endl;
				continue;
			}
			
			OnOff = input[0] - '0';
			
			break;
		}
		
		// Установка флага бесконечного режима
		if (OnOff == 1)
		{
			game.gameMode |= static_cast<uint32_t>(GameSettingsBits::IsGameInfinite);
		}
		else
		{
			game.gameMode &= ~static_cast<uint32_t>(GameSettingsBits::IsGameInfinite);
		}

		// Настройка режима ускорения игрока
		while (true)
		{
			std::cout << "switch on / off Acceleration Player Mode (keys 1 or 0)" << std::endl;
			std::string input;
			std::getline(std::cin, input);

			// Валидация ввода
			if (input.length() != 1 || (input[0] != '0' && input[0] != '1'))
			{
				std::cout << "Incorrect keys! Please enter only 0 or 1." << std::endl;
				continue;
			}

			OnOff = input[0] - '0';

			break;
		}

		// Установка флага режима ускорения
		if (OnOff == 1)
		{
			game.gameMode |= static_cast<uint32_t>(GameSettingsBits::IsGameWithAcceleration);
		}
		else
		{
			game.gameMode &= ~static_cast<uint32_t>(GameSettingsBits::IsGameWithAcceleration);
		}
		
		std::cout << "Settings configured! Starting game..." << std::endl;
	}
}

