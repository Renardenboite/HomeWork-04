#include "Constants.h"
#include "Obstacle.h"
#include "Game.h"

namespace ApplesGame
{
	void initObstacle(Obstacle& obstacle, const Game& game)
	{
		obstacle.position = GetRandomPositionInScreen(SCREEN_WIDTH - OBSTACLE_SIZE, SCREEN_HEIGHT - OBSTACLE_SIZE);

		obstacle.sprite.setTexture(game.obstacleTexture);
		SetSpriteSize(obstacle.sprite, OBSTACLE_SIZE, OBSTACLE_SIZE);
		SetSpriteRelativeOrigin(obstacle.sprite, 0.5f, 0.5f);
	}
	void DrawObstacle(Obstacle& obstacle, sf::RenderWindow& window)
	{
		obstacle.sprite.setPosition(obstacle.position.x, obstacle.position.y);
		window.draw(obstacle.sprite);
	}
}