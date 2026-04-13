#pragma once
#include <SFML/Graphics.hpp>
#include "Constants.h"
#include "Math.h"
//#include "Game.h"

namespace ApplesGame
{
	//

	enum class PlayerDirection
	{
		Right = 0,
		Up,
		Left,
		Down
	};

	struct Player
	{
		Position2D position;
		float speed = INITIAL_SPEED;
		PlayerDirection direction = PlayerDirection::Up;
		sf::Sprite sprite;
	};

	struct Game;

	void initPlayer(Player& player, const Game& game);
	void SetPlayerDirection(Player& player, PlayerDirection direction);
	void SetPlayerPosition(Player& player, const Position2D& position);
	void SetPlayerSpeed(Player& player, float speed);
	float GetPlayerSpeed(const Player& player);
	Rectangle GetPlayerCollider(const Player& player);
	void UpdatePlayer(Player& player, float deltaTime);
	void DrawPlayer(Player& plater, sf::RenderWindow& window);
}