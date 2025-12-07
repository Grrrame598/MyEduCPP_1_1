#pragma once
#include <string>
#include <array>
#include <vector>
#include "Constants.h"

namespace ApplesGame
{
	struct Game;  // Forward declaration

	// Структура записи рекорда
	struct HighScoresManager
	{	
		std::string playerName;
		int randomScore;
	};
	
	// Генерация таблицы рекордов
	void GenerateHighScoresTable(const Game& game);
	// Сортировка таблицы рекордов
	void SortHighScoresTable();

	// Таблица рекордов
	extern std::vector<HighScoresManager> highScoresTable;
}
