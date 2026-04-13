#include "Constants.h"
#include "Apple.h"
#include "Game.h"

namespace ApplesGame
{
	void initApple(Apple& apple, const Game& game)
	{
		apple.position = GetRandomPositionInScreen(SCREEN_WIDTH - APPLE_SIZE, SCREEN_HEIGHT - APPLE_SIZE);
		apple.sprite.setTexture(game.appleTexture);
		SetSpriteSize(apple.sprite, APPLE_SIZE, APPLE_SIZE);
		SetSpriteRelativeOrigin(apple.sprite, 0.5f, 0.5f);
	}		

	void DrawApple(Apple& apple, sf::RenderWindow& window)
	{
		apple.sprite.setPosition(apple.position.x, apple.position.y);
		window.draw(apple.sprite);
	}	
}