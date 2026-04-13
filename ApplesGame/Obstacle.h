#pragma once
#include <SFML/Graphics.hpp>
#include "Constants.h"
#include "Math.h"

namespace ApplesGame
{
	struct Obstacle
	{
		Position2D position;
		sf::Sprite sprite;
	};

	struct Game;

	void initObstacle(Obstacle& obstacle, const Game& game);
	void DrawObstacle(Obstacle& obstacle, sf::RenderWindow& window);
}