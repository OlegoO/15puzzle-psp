#include "GameEngine.h"

#include <stdlib.h>

GameEngine::TileItem GameEngine::Tiles[16];
int GameEngine::moveCount = 0;
int GameEngine::elapsedMs = 0;
int GameEngine::slideMs = 0;
int GameEngine::slideTile = 0;

void GameEngine::Init()
{
	for (int index = 0; index < 16; index++)
	{
		int cell = (index + 15) % 16;		// tile 1 is in the first cell, the empty one is the last
		Tiles[index] = { cell % 4, cell / 4, 0, 0 };
	}
}

void GameEngine::NewGame(unsigned seed)
{
	srand(seed);
	Init();

	do		// random moves, not random places: such a board can always be solved
	{
		for (int index = 0; index < 212; index++)
		{
			switch (rand() / 7 % 4)
			{
			case 0: MoveUp(); break;
			case 1: MoveRight(); break;
			case 2: MoveDown(); break;
			case 3: MoveLeft(); break;
			}
		}
	}
	while (IsUserWin());

	EndSlide();
	moveCount = 0;
	elapsedMs = 0;
}

// The tile at (dx, dy) from the empty cell goes into it.
bool GameEngine::Move(int dx, int dy)
{
	TileItem& empty = Tiles[0];

	for (int index = 1; index < 16; index++)
	{
		TileItem& tile = Tiles[index];

		if (tile.X == empty.X + dx && tile.Y == empty.Y + dy)
		{
			EndSlide();
			tile.X -= dx;
			tile.Y -= dy;
			empty.X += dx;
			empty.Y += dy;
			tile.XOffset = dx * TILE_SIZE;
			tile.YOffset = dy * TILE_SIZE;
			slideTile = index;
			slideMs = SLIDE_MS;
			moveCount++;
			return true;
		}
	}

	return false;
}

void GameEngine::EndSlide()
{
	Tiles[slideTile].XOffset = Tiles[slideTile].YOffset = 0;
	slideMs = 0;
}

bool GameEngine::Update(int ms)
{
	if (moveCount > 0 && (IsSliding() || !IsUserWin()))		// the clock starts with the first move
		elapsedMs += ms;

	if (!IsSliding())
		return false;

	slideMs -= ms;

	if (slideMs <= 0)
	{
		EndSlide();
		return true;
	}

	TileItem& tile = Tiles[slideTile];
	int left = (TILE_SIZE * slideMs + SLIDE_MS - 1) / SLIDE_MS;
	tile.XOffset = tile.XOffset ? (tile.XOffset > 0 ? left : -left) : 0;
	tile.YOffset = tile.YOffset ? (tile.YOffset > 0 ? left : -left) : 0;
	return false;
}

bool GameEngine::IsUserWin()
{
	for (int index = 1; index < 16; index++)
	{
		if (Tiles[index].X != (index - 1) % 4 || Tiles[index].Y != (index - 1) / 4)
			return false;
	}

	return true;
}
