#pragma once
#include <string>
#include <sstream>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "Constants.h"
//#include <unordered_map>
#include <vector>
#include <algorithm>

namespace ApplesGame
{
	struct RecordTable
	{
		//std::unordered_map<std::string, int> recordsTable;
		std::vector<std::pair<std::string, int>> recordsTable;
		const char* PLAYER_NAME = "Player";
	};

	struct Game;

	void InitTable(RecordTable& recordtable, Game& game);
	void AddUserToTable(RecordTable& recordtable, Game& game);
	void SortTable(RecordTable& recordtable, Game& game);
}
