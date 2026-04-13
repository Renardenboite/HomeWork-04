#include "Math.h"
#include <cstdlib>
#include <SFML/Graphics.hpp>

namespace ApplesGame
{
	Position2D GetRandomPositionInScreen(float screenWidth, float screenHeigth)
	{
		Position2D result;
		result.x = rand() / (float)RAND_MAX * screenWidth;
		result.y = rand() / (float)RAND_MAX * screenHeigth;
		return result;
	}

	Position2D DeletedApples(float screenWidth, float screenHeigth)
	{
		Position2D result;
		result.x = screenWidth + 100;
		result.y = screenHeigth + 100;
		return result;
	}

	bool IsRectangesCollide(Position2D rect1Position, Vector2D rect1Size, Position2D rect2Position, Vector2D rect2Size)
	{
		float dx = (float)fabs(rect1Position.x - rect2Position.x);
		float dy = (float)fabs(rect1Position.y - rect2Position.y);
		return (dx <= (rect1Size.x + rect2Size.x) / 2.f &&
		    	dy <= (rect1Size.y + rect2Size.y) / 2.f);
	}

	bool IsSquaresCollide(Position2D square1Position, float square1Radius, Position2D square2Position, float square2Radius)
	{
		float squareDistance = (square1Position.x - square2Position.x) * (square1Position.x - square2Position.x) +
							   (square1Position.y - square2Position.y) * (square1Position.y - square2Position.y);
		float squareRadiusSum = (square1Radius + square2Radius) * (square1Radius + square2Radius);
		return (squareDistance <= squareRadiusSum);
	}
	void SetSpriteSize(sf::Sprite& sprite, float desiredWidth, float desiredHeight)
	{
		sf::FloatRect spriteRect =  sprite.getLocalBounds();
		sf::Vector2f scale = { desiredWidth / spriteRect.width, desiredHeight / spriteRect.height };
		sprite.setScale(scale);
	}
	void SetSpriteRelativeOrigin(sf::Sprite& sprite, float originX, float originY)
	{
		sf::FloatRect spriteRect = sprite.getLocalBounds();
		sprite.setOrigin(originX * spriteRect.width, originY * spriteRect.height);
	}
}