#include "HighScores.h"
#include "Game.h"
#include "Constants.h"
#include <random>
#include <vector>
#include <algorithm>
#include <iterator>

namespace ApplesGame
{
	// Таблица рекордов
	std::vector<HighScoresManager> highScoresTable;

	// Генерация таблицы рекордов
	void GenerateHighScoresTable(const Game& game)
	{
		// Инициализация генератора случайных чисел
		static std::random_device rd;
		static std::mt19937 gen(rd());
		// Флаг первой инициализации таблицы
		static bool isInitialized = false;
		
		if (!isInitialized)
		{
			// Резервирование и инициализация размера вектора
			highScoresTable.reserve(MAX_HIGH_SCORES + 3);
			highScoresTable.resize(MAX_HIGH_SCORES);
			// Первая инициализация - генерируем всю таблицу
			// Добавление результата игрока
			highScoresTable[0].playerName = "Player";
			highScoresTable[0].randomScore = game.numEatenApples;

			// Выбор случайных имен соперников
			std::vector<std::string> selectedNames;
			std::sample(
				std::begin(RIVAL_PLAYERS_NAME), 
				std::end(RIVAL_PLAYERS_NAME),
				std::back_inserter(selectedNames),
				MAX_HIGH_SCORES - 1,  
				gen
			);
		
			// Заполнение остальных записей
			for (int i = 1; i < MAX_HIGH_SCORES; i++)
			{
				highScoresTable[i].randomScore = GetRandomNum(1000); 
				highScoresTable[i].playerName = selectedNames[i-1];
			}
			
			isInitialized = true;
		}
		else
		{
			// Обновление только записи игрока, если результат лучше
			for (int i = 0; i < MAX_HIGH_SCORES; i++)
			{
				if (highScoresTable[i].playerName == "Player")
				{
					// Обновляем только если новый результат лучше
					if (game.numEatenApples > highScoresTable[i].randomScore)
					{
						highScoresTable[i].randomScore = game.numEatenApples;
					}
					break;
				}
			}
		}
	}
	
	// Сортировка таблицы рекордов
	void SortHighScoresTable()
	{
		std::sort(highScoresTable.begin(), highScoresTable.end(), 
			[](const HighScoresManager& a, const HighScoresManager& b) {

				if (a.randomScore != b.randomScore)
				{
					return a.randomScore > b.randomScore;
				}
	
				return a.playerName < b.playerName;
			});
	}
}
