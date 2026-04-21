#include "Game.h"
#include <cassert>

namespace ApplesGame
{
	void DrawGameMods(Game& game, float deltaTime, sf::RenderWindow& window, GameText& gametext, RecordTable& recordsTable)
	{		
		window.draw(game.background);
		for (int i = 0; i < 5; ++i)
		{
			window.draw(gametext.gameTextArr[i]);
		}
		
			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad8))
			{
				game.gameMode |= static_cast<uint32_t>(Game::GameSettingsBits::IsGameInfinite);
				game.gameMode |= static_cast<uint32_t>(Game::GameSettingsBits::IsGameWithAcceleration);
				game.gameMode |= static_cast<uint32_t>(Game::GameSettingsBits::IsModeChoosen);
				window.clear();
			}
			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad6))
			{
				game.gameMode |= static_cast<uint32_t>(Game::GameSettingsBits::IsGameInfinite);
				game.gameMode |= static_cast<uint32_t>(Game::GameSettingsBits::IsModeChoosen);
				window.clear();
			}
			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad2))
			{
				game.gameMode |= static_cast<uint32_t>(Game::GameSettingsBits::IsGameInfinite);
				game.gameMode |= static_cast<uint32_t>(Game::GameSettingsBits::IsGameWithAcceleration);
				game.gameMode |= static_cast<uint32_t>(Game::GameSettingsBits::IsGameHardcoreMode);
				game.gameMode |= static_cast<uint32_t>(Game::GameSettingsBits::IsModeChoosen);
				window.clear();
			}
			
			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad4) /* && !game.test1*/)
			{				
				window.draw(gametext.gameTextArr[5]);
				if (sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad7))
				{
					game.gameMode |= static_cast<uint32_t>(Game::GameSettingsBits::IsGameInfinite);
				}
				window.draw(gametext.gameTextArr[6]);
				if (sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad1))
				{
					game.gameMode |= static_cast<uint32_t>(Game::GameSettingsBits::IsGameWithAcceleration);
				}
				window.draw(gametext.gameTextArr[7]);
				if (sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad3))
				{
					game.gameMode |= static_cast<uint32_t>(Game::GameSettingsBits::IsGameHardcoreMode);
					//game.test1 = true;					
				}
				window.draw(gametext.gameTextArr[8]);
				if (sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad5))
				{
					game.gameMode |= static_cast<uint32_t>(Game::GameSettingsBits::IsModeChoosen);
					window.clear();
				}				
			}
			if (game.gameMode & (1 << 3))
			{
				initGame(game, gametext, recordsTable);
			}
	}

	void StartPlayingState(Game& game, GameText& gametext)
	{
		SetPlayerPosition(game.player, { SCREEN_WIDTH / 2.f, SCREEN_HEIGHT / 2.f });
		SetPlayerSpeed(game.player, INITIAL_SPEED);
		SetPlayerDirection(game.player, PlayerDirection::Right);
		// Init apples
		for (int i = 0; i < game.appleCount; ++i)
		{
			initApple(game.apples[i], game);
		}

		// Init rocks
		for (int i = 0; i < NUM_OBSTACLES; ++i)
		{
			initObstacle(game.obstacles[i], game);
		}

		game.numEatenApples = 0;
		game.isGameFinished = false;
		game.gameFinishTime = 0;
		gametext.scoreText.setString("Apples eaten: " + std::to_string(game.numEatenApples));
	}

	void UpdatePlayingState(Game& game, float deltaTime, GameText& gametext, sf::RenderWindow& window, RecordTable& recordsTable)
	{
		// Handle input
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
		{
			SetPlayerDirection(game.player, PlayerDirection::Right);
		}
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
		{
			SetPlayerDirection(game.player, PlayerDirection::Up);
		}
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
		{
			SetPlayerDirection(game.player, PlayerDirection::Left);
		}
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
		{
			SetPlayerDirection(game.player, PlayerDirection::Down);
		}

		UpdatePlayer(game.player, deltaTime);

		// Find player collisions with apples
		for (int i = 0; i < game.appleCount; ++i)
		{
			if (IsSquaresCollide(game.player.position, PLAYER_SIZE / 2.f,
				game.apples[i].position, APPLE_SIZE / 2.f))
			{
				if (game.gameMode & (1 << 0))
				{
					game.apples[i].position = GetRandomPositionInScreen(SCREEN_WIDTH, SCREEN_HEIGHT);
				}
				else
				{
					game.apples[i].position = DeletedApples(SCREEN_WIDTH, SCREEN_HEIGHT);
					//game.appleCount = game.appleCount - 1;
				}
				++game.numEatenApples;
				if (game.gameMode & (1 << 1))
				{
					game.player.speed += ACCELERATION;
				}
				else 
				{
					game.player.speed += 0;
				}
				game.applesEatSound.play();
				gametext.scoreText.setString("Apples eaten: " + std::to_string(game.numEatenApples));
			}
		}

		// Find player collisions with rocks
		for (int i = 0; i < NUM_OBSTACLES; ++i)
		{
			if (IsRectangesCollide(game.player.position, { PLAYER_SIZE, PLAYER_SIZE }, game.obstacles[i].position, { OBSTACLE_SIZE, OBSTACLE_SIZE }))
			{
				StartGameoverState(game, gametext, recordsTable);
			}
		}

		// Check screen borders collision
		if (game.player.position.x - PLAYER_SIZE / 2.f < 0.f || game.player.position.x + PLAYER_SIZE / 2.f > SCREEN_WIDTH ||
			game.player.position.y - PLAYER_SIZE / 2.f < 0.f || game.player.position.y + PLAYER_SIZE / 2.f > SCREEN_HEIGHT)
		{
			StartGameoverState(game, gametext, recordsTable);
		}
	}

	void StartGameoverState(Game& game, GameText& gametext, RecordTable& recordTable)
	{
		game.isGameFinished = true;
		game.gameFinishTime = 0.f;
		game.GameOverSound.play();

		AddUserToTable(recordTable, game);
		SortTable(recordTable, game);

		gametext.gameOverScoreText.setString("Your scores: " + std::to_string(game.numEatenApples));
	}

	void UpdateGameoverState(Game& game, float deltaTime, GameText& gametext)
	{
		if (game.gameFinishTime <= PAUSE_LENGTH)
		{
			game.gameFinishTime += deltaTime;
			game.background.setFillColor(sf::Color::Red);
		}
		else
		{
			// Reset backgound
			game.background.setFillColor(sf::Color::Black);
			StartPlayingState(game, gametext);
		}
	}

	void initGame(Game& game, GameText& gametext, RecordTable& recordsTable)
	{
		initPlayer(game.player, game);
		// Init apples
		if (game.gameMode & (1 << 2))
		{
			game.appleCount = 50;
		}
		else 
		{
			game.appleCount = 20;
		}
		game.apples = new Apple[game.appleCount];

		InitTable(recordsTable, game);

		/*game.recordsTable =
		{
		{"John", game.appleCount - 3 },
		{"Jane", game.appleCount / 2 },
		{"Alice", game.appleCount - 15 },
		{"Bob", game.appleCount / 4 },
		{"Clementine", game.appleCount / 5 },
		};*/
		StartPlayingState(game, gametext);
	}

	void UpdateGame(Game& game, float deltaTime, GameText& gametext, sf::RenderWindow& window, RecordTable& recordsTable)
	{
		// Update game state
		if (!game.isGameFinished)
		{
			UpdatePlayingState(game, deltaTime, gametext, window, recordsTable);
		}
		else
		{
			UpdateGameoverState(game, deltaTime, gametext);
		}
	}

	void initTextAndWindow(Game& game, sf::RenderWindow& window, GameText& gametext)
	{
		assert(game.playerTexture.loadFromFile(RESOURCES_PATH + "\\Player.png"));
		assert(game.appleTexture.loadFromFile(RESOURCES_PATH + "\\Apple.png"));
		assert(game.obstacleTexture.loadFromFile(RESOURCES_PATH + "\\Rock.png"));
		assert(game.eatApplesSoundBuffer.loadFromFile(RESOURCES_PATH + "\\AppleEat.wav"));
		assert(game.GameOverSoundBuffer.loadFromFile(RESOURCES_PATH + "\\Death.wav"));
		assert(gametext.font.loadFromFile(RESOURCES_PATH + "\\Fonts\\Roboto-Italic.ttf"));

		game.background.setSize(sf::Vector2f(SCREEN_WIDTH, SCREEN_HEIGHT));
		game.background.setFillColor(sf::Color::Black);
		game.background.setPosition(0.f, 0.f);

		game.applesEatSound.setBuffer(game.eatApplesSoundBuffer);
		game.GameOverSound.setBuffer(game.GameOverSoundBuffer);

		gametext.scoreText.setFont(gametext.font);
		gametext.scoreText.setCharacterSize(20);
		gametext.scoreText.setFillColor(sf::Color::White);
		gametext.scoreText.setPosition(20.f, 10.f);

		gametext.controlsHintText.setFont(gametext.font);
		gametext.controlsHintText.setCharacterSize(20);
		gametext.controlsHintText.setFillColor(sf::Color::White);
		gametext.controlsHintText.setString("Use arrows to move, ESC for exit");
		gametext.controlsHintText.setPosition(SCREEN_WIDTH - gametext.controlsHintText.getGlobalBounds().width - 20.f, 10.f);

		gametext.gameOverText.setFont(gametext.font);
		gametext.gameOverText.setCharacterSize(100);
		gametext.gameOverText.setFillColor(sf::Color::Black);
		gametext.gameOverText.setPosition(SCREEN_WIDTH / 2.f - 200.f, SCREEN_HEIGHT / 2.f - 50.f);
		gametext.gameOverText.setString("Game Over");

		gametext.gameOverScoreText.setFont(gametext.font);
		gametext.gameOverScoreText.setCharacterSize(30);
		gametext.gameOverScoreText.setFillColor(sf::Color::White);
		gametext.gameOverScoreText.setPosition(SCREEN_WIDTH / 2.f - gametext.controlsHintText.getGlobalBounds().width / 4.f, SCREEN_HEIGHT / 2.f + 50.f);
		
		for (int i = 0; i < 5; ++i)
		{
			gametext.gameTextArr[i].setFont(gametext.font);
			gametext.gameTextArr[i].setCharacterSize(30);
			gametext.gameTextArr[i].setFillColor(sf::Color::White);
			gametext.gameTextArr[i].setPosition(40.f, 5.f + i * 25.f);
		}
		for (int i = 5; i < 9; ++i)
		{
			gametext.gameTextArr[i].setFont(gametext.font);
			gametext.gameTextArr[i].setCharacterSize(25);
			gametext.gameTextArr[i].setFillColor(sf::Color::White);
			gametext.gameTextArr[i].setPosition(40.f, 5.f + i * 30.f);
		}

		gametext.gameTextArr[0].setString("Choose  from NumPad: ");
		gametext.gameTextArr[1].setString("8 mode: 20 apples with acceleration");
		gametext.gameTextArr[2].setString("6 mode: 20 apples without acceleration");
		gametext.gameTextArr[3].setString("2 mode: 50 apples with acceleration");
		gametext.gameTextArr[4].setString("4 mode: choose all settings");
		gametext.gameTextArr[5].setString("Choose Infinite Mode from NumPad(7 to yes, 9 to no) :");
		gametext.gameTextArr[6].setString("Choose Acceleration Mode from NumPad(1 to yes, 9 to no) :");
		gametext.gameTextArr[7].setString("Choose Apples Count from NumPad(3 to 50 apples, 9 to 20 apples) :");
		gametext.gameTextArr[8].setString("Press 5 from NumPad to start");
	}

	void DrawWindow(Game& game, float deltaTime, sf::RenderWindow& window, GameText& gametext, RecordTable& recordsTable)
	{
		if (!(game.gameMode & (1 << 3)))
		{
			DrawGameMods(game, deltaTime, window, gametext, recordsTable);
		}
		else
		{
			UpdateGame(game, deltaTime, gametext, window, recordsTable);
			DrawGame(game, window, gametext, recordsTable);
		}
	}

	void DrawGame(Game& game, sf::RenderWindow& window, GameText& gametext, RecordTable& recordsTable)
	{
		window.draw(game.background);
		DrawPlayer(game.player, window);
		for (int i = 0; i < game.appleCount; ++i)
			{
				DrawApple(game.apples[i], window);				
			}			
					
		for (int i = 0; i < NUM_OBSTACLES; ++i)
			{
				DrawObstacle(game.obstacles[i], window);
			}

		if (!game.isGameFinished)
		{			
			window.draw(gametext.scoreText);
			window.draw(gametext.controlsHintText);
		}
		else
		{
			DrawRecords(game,  window, gametext, recordsTable);
			window.draw(gametext.gameOverText);
			window.draw(gametext.gameOverScoreText);
		}
	}

	void DrawRecords(Game& game, sf::RenderWindow& window, GameText& gametext, RecordTable& recordsTable)
	{		
		for (int i = 0; i < recordsTable.recordsTable.size(); ++i)
		{
			sf::Text text;
			std::stringstream sstream;
			sstream << i + 1 << ". " << recordsTable.recordsTable[i].first << ": " << recordsTable.recordsTable[i].second;
			text.setString(sstream.str());
			text.setFont(gametext.font);
			text.setCharacterSize(24);
			text.setPosition(40.f, 5.f + i * 25.f);
			if (recordsTable.recordsTable[i].first == recordsTable.PLAYER_NAME)
			{
				text.setFillColor(sf::Color::Green);
			}
			else
			{
				text.setFillColor(sf::Color::White);
			}
			window.draw(text);
		}
	}

	void DeinializationGame(Game& game)
	{
		delete[] game.apples;
	}
}