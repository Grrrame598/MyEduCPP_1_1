#include "UI.h"
#include "Game.h"
#include <string>
#include "HighScores.h"

namespace ApplesGame
{
	// Инициализация UI
	void InitUI(UIState& uiState, const sf::Font& font)
	{
		// Настройка текста окончания игры
		uiState.isGameOverTextVisible = false;
		uiState.gameOverText.setFont(font);
		uiState.gameOverText.setCharacterSize(48);
		uiState.gameOverText.setStyle(sf::Text::Bold);
		uiState.gameOverText.setFillColor(sf::Color::Red);
		uiState.gameOverText.setString("GAME OVER\n press space");
		sf::FloatRect textRect = uiState.gameOverText.getLocalBounds();
		uiState.gameOverText.setOrigin(textRect.left + textRect.width / 2.0f,
			textRect.top + textRect.height / 2.0f);
		
		InitScoresTable(uiState, font);
	}
	// Инициализация таблицы рекордов
	void InitScoresTable(UIState& uiState, const sf::Font& font)
	{
		uiState.highScoresText.setFont(font);
		uiState.highScoresText.setCharacterSize(20);
		uiState.highScoresText.setStyle(sf::Text::Bold);
		uiState.highScoresText.setFillColor(sf::Color::White);
	}

	// Отрисовка таблицы рекордов
	void DrawScoresTable(UIState& uiState, sf::RenderWindow& window)
	{
		for (int i = 0; i < MAX_HIGH_SCORES; i++)
		{
			// Выделение записи игрока желтым цветом
			if (highScoresTable[i].playerName == "Player")
			{
				int score = highScoresTable[i].randomScore;
				std::string name = highScoresTable[i].playerName;
				uiState.highScoresText.setFillColor(sf::Color::Yellow);
				uiState.highScoresText.setPosition(window.getSize().x - 180, window.getSize().y - 590 + 25 * i);
				std::string line = std::to_string(i + 1) + ". " + name + "     " + std::to_string(score);
				uiState.highScoresText.setString(line);
				window.draw(uiState.highScoresText);
			}
			else
			{
				int score = highScoresTable[i].randomScore;
				std::string name = highScoresTable[i].playerName;
				uiState.highScoresText.setFillColor(sf::Color::White);
				uiState.highScoresText.setPosition(window.getSize().x -180, window.getSize().y - 590 + 25 * i);
				std::string line = std::to_string(i + 1) + ". " + name + "     " + std::to_string(score);
				uiState.highScoresText.setString(line);
				window.draw(uiState.highScoresText);
			}
		}
	}


	// Обновление состояния UI
	void UpdateUI(UIState& uiState, const struct Game& game, float deltaTime)
	{
		uiState.isGameOverTextVisible = game.gameOver;		
	}

	// Отрисовка UI
	void DrawUI(UIState& uiState, sf::RenderWindow& window)
	{
		if (uiState.isGameOverTextVisible)
		{
			uiState.gameOverText.setPosition(window.getSize().x / 2.f, window.getSize().y / 2.f);
			window.draw(uiState.gameOverText);
		}
	}
}
