#pragma once
#include "SFML/Graphics.hpp"

namespace ApplesGame
{
	// Состояние пользовательского интерфейса
	struct UIState
	{
		bool isGameOverTextVisible = false;

		sf::Text gameOverText;
		sf::Text highScoresText;
	};

	void InitUI(UIState& uiState, const sf::Font& font);
	void UpdateUI(UIState& uiState, const struct Game& game, float deltaTime);
	void DrawUI(UIState& uiState, sf::RenderWindow& window);
	void DrawScoresTable(UIState& uiState, sf::RenderWindow& window);
	void InitScoresTable(UIState& uiState, const sf::Font& font);
}
