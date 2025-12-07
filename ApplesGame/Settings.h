#pragma once
#include "SFML/Graphics.hpp"

namespace ApplesGame
{
	struct Game;  
	
	// Битовые флаги настроек игры
	enum class GameSettingsBits
	{
		IsGameInfinite = 1 << 0,
		IsGameWithAcceleration = 1 << 1,
	};
	
	// Настройка игровых режимов
	void SwitchOnOff(Game& game);
}
