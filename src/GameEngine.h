#pragma once

// The board and the rules. No PSP or SDL calls here, so it is tested on a computer as well.
class GameEngine
{
public:
	static constexpr int SLIDE_MS = 120;	// how long a tile slides into its new cell
	static constexpr int TILE_SIZE = 60;

	struct TileItem
	{
		int X;
		int Y;
		int XOffset;	// pixels left to slide
		int YOffset;
	};

	static TileItem Tiles[16];		// 0 is the empty cell

	static void NewGame(unsigned seed);
	static bool Update(int ms);		// moves time and tiles; true when a tile has just stopped

	static int GetMoveCount() { return moveCount; }
	static int GetElapsedSeconds() { return elapsedMs / 1000; }

	// The arrow shows where the tile goes, not the empty cell.
	static bool MoveLeft() { return Move(1, 0); }
	static bool MoveRight() { return Move(-1, 0); }
	static bool MoveUp() { return Move(0, 1); }
	static bool MoveDown() { return Move(0, -1); }

	static bool IsSliding() { return slideMs > 0; }
	static bool IsUserWin();

private:
	static int moveCount;
	static int elapsedMs;
	static int slideMs;
	static int slideTile;

	static void Init();
	static bool Move(int dx, int dy);
	static void EndSlide();
};
