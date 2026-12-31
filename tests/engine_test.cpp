// Rules of the game, without a PSP: cmake -B build-host && cmake --build build-host && ctest --test-dir build-host
#include <stdio.h>
#include <stdlib.h>

#include <set>

#include "GameEngine.h"

typedef GameEngine E;

#define CHECK(what) do { if (!(what)) { printf("FAIL line %d: %s\n", __LINE__, #what); exit(1); } } while (0)

static bool Slide(int way)
{
	switch (way)
	{
	case 0: return E::MoveLeft();
	case 1: return E::MoveRight();
	case 2: return E::MoveUp();
	default: return E::MoveDown();
	}
}

static bool Solvable()		// parity of the permutation against the row of the empty cell
{
	int cells[16] = { 0 }, inversions = 0;

	for (int i = 0; i < 16; i++)
		cells[E::Tiles[i].Y * 4 + E::Tiles[i].X] = i;

	for (int a = 0; a < 16; a++)
		for (int b = a + 1; b < 16; b++)
			inversions += cells[a] && cells[b] && cells[a] > cells[b];

	return (inversions + E::Tiles[0].Y) % 2 == 1;
}

static void CheckBoard()
{
	std::set<int> cells;

	for (const E::TileItem& tile : E::Tiles)
	{
		CHECK(tile.X >= 0 && tile.X < 4 && tile.Y >= 0 && tile.Y < 4);
		cells.insert(tile.Y * 4 + tile.X);
	}

	CHECK(cells.size() == 16);
}

int main()
{
	std::set<int> firstCells;

	for (unsigned seed = 0; seed < 5000; seed++)
	{
		E::NewGame(seed);
		CheckBoard();
		CHECK(Solvable());
		CHECK(!E::IsUserWin() && !E::IsSliding());
		CHECK(E::GetMoveCount() == 0 && E::GetElapsedSeconds() == 0);
		firstCells.insert(E::Tiles[1].Y * 4 + E::Tiles[1].X);

		for (int i = 0; i < 50; i++)
		{
			int moves = E::GetMoveCount();
			bool moved = Slide(rand() % 4);
			CHECK(E::GetMoveCount() == moves + moved);		// a push against the wall is not a move
			CheckBoard();
		}
	}

	CHECK(firstCells.size() == 16);

	E::NewGame(1);
	E::Update(5000);
	CHECK(E::GetElapsedSeconds() == 0);		// the clock waits for the first move

	int way = 0;
	while (!Slide(way)) way++;
	CHECK(E::IsSliding());
	int stops = 0, last = E::TILE_SIZE;

	for (int ms = 0; ms < E::SLIDE_MS; ms += 10)
	{
		stops += E::Update(10);
		int left = 0;
		for (const E::TileItem& tile : E::Tiles) left += abs(tile.XOffset) + abs(tile.YOffset);
		CHECK(left < last);
		last = left;
	}

	CHECK(stops == 1 && last == 0 && !E::IsSliding());
	E::Update(3000);
	CHECK(E::GetElapsedSeconds() == 3);

	const int back[] = { 1, 0, 3, 2 };		// a move and its opposite give the same board
	E::TileItem before = E::Tiles[0];
	way = 0;
	while (!Slide(way)) way++;
	CHECK(Slide(back[way]) && E::Tiles[0].X == before.X && E::Tiles[0].Y == before.Y);

	printf("ENGINE OK\n");
}
