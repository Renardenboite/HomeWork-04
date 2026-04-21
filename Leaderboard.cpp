#include "Leaderboard.h"
#include "Game.h"

namespace ApplesGame
{
	void InitTable(RecordTable& recordtable, Game& game)
	{
		recordtable.recordsTable =
		{
		{"John", game.appleCount - 3 },
		{"Jane", game.appleCount / 2 },
		{"Alice", game.appleCount - 15 },
		{"Bob", game.appleCount / 4 },
		{"Clementine", game.appleCount / 5 },
		};
	}

	void AddUserToTable(RecordTable& recordtable, Game& game)
	{		
		recordtable.recordsTable.push_back({ recordtable.PLAYER_NAME, game.numEatenApples });
	}

	void SortTable(RecordTable& recordtable, Game& game)
	{
		std::sort(recordtable.recordsTable.begin(), recordtable.recordsTable.end(), [](auto a, auto b) { return a.second > b.second; });
	}
}
