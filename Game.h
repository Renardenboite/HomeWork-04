#pragma once
#include <string>
#include <sstream>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "Math.h"
#include "Constants.h"
#include "Apple.h"
#include "Player.h"
#include "Obstacle.h"
//#include <unordered_map>
#include "Leaderboard.h"

namespace ApplesGame
{
	
	struct Game
	{
		enum class GameSettingsBits
		{
			IsGameInfinite = 1 << 0,
			IsGameWithAcceleration = 1 << 1,
			IsGameHardcoreMode = 1 << 2,
			IsModeChoosen = 1 << 3,
		};
		
		//std::unordered_map<std::string, int> recordsTable;
				
		uint32_t gameMode = 0;
		Player player;
		Apple *apples;
		int appleCount;
		Obstacle obstacles[NUM_OBSTACLES];
		bool test1 = false;

		//Global game data
		int numEatenApples = 0;
		bool isGameFinished = false;
		float gameFinishTime = 0;
		sf::RectangleShape background;

		sf::Sound applesEatSound;
		sf::Sound GameOverSound;

		// Resources
		sf::Texture playerTexture;
		sf::Texture appleTexture;
		sf::Texture obstacleTexture;
		sf::SoundBuffer eatApplesSoundBuffer;
		sf::SoundBuffer GameOverSoundBuffer;		
	};

	struct GameText
	{
		sf::Font font;
		sf::Text scoreText;
		sf::Text controlsHintText;
		sf::Text gameOverText;
		sf::Text gameOverScoreText;
		sf::Text gameTextArr[9];
		
		//std::vector<sf::Text> recordsTableTexts;
	};

	struct RecordTable;

	void initGame(Game& game, GameText& gametext, RecordTable& recordsTable);
	void UpdateGame(Game& game, float deltaTime, GameText& gametext, sf::RenderWindow& window, RecordTable& recordsTable);
	void initTextAndWindow(Game& game, sf::RenderWindow& window, GameText& gametext);
	void DrawWindow(Game& game, float deltaTime, sf::RenderWindow& window, GameText& gametext, RecordTable& recordsTable); //
	void DrawGameMods(Game& game, float deltaTime, sf::RenderWindow& window, GameText& gametext, RecordTable& recordsTable);
	void DrawRecords(Game& game, sf::RenderWindow& window, GameText& gametext, RecordTable& recordsTable);
	void DrawGame(Game& game, sf::RenderWindow& window, GameText& gametext, RecordTable& recordsTable);
	void DeinializationGame(Game& game);

	void StartPlayingState(Game& game, GameText& gametext);
	void UpdatePlayingState(Game& game, float deltaTime, GameText& gametext, sf::RenderWindow& window, RecordTable& recordsTable);

	void StartGameoverState(Game& game, GameText& gametext, RecordTable& recordsTable);
	void UpdateGameoverState(Game& game, float deltaTime, GameText& gametext);
}