#include "GameApp.h"

#include <pspctrl.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "GameEngine.h"
#include "Resources.h"

#define FIELD_X 120
#define FIELD_Y 16
#define LOGO_MS 2000

static const unsigned CONFIRM = PSP_CTRL_CROSS | PSP_CTRL_CIRCLE | PSP_CTRL_START;

GameMode gameMode = GM_Logo;

bool GameApp::Create()
{
	if (!screen.Open())
		return false;

	logo = screen.LoadPicture("Res/logo.png");
	background = screen.LoadPicture("Res/background.png");
	tiles = screen.LoadPicture("Res/tiles.png");

	for (const Resources& language : Resources::Available)
		selectLanguageMenu.MenuItems.push_back(language.languageName);

	return logo && background && tiles;
}

void GameApp::Destroy()
{
	SDL_DestroyTexture(tiles);
	SDL_DestroyTexture(background);
	SDL_DestroyTexture(logo);
	screen.Close();
}

void GameApp::NewGame()
{
	GameEngine::NewGame((unsigned)time(nullptr) ^ (unsigned)SDL_GetPerformanceCounter());
	gameMode = GM_Game;
}

void GameApp::ShowAbout()
{
	prevGameMode = gameMode;
	gameMode = GM_About;
}

// Returns true when the selected line is chosen.
bool GameApp::UpdateMenu(GameMenu& menu, unsigned pressed)
{
	if (pressed & PSP_CTRL_UP)
	{
		menu.SelectPrevElement();
		screen.PlayClick();
	}
	else if (pressed & PSP_CTRL_DOWN)
	{
		menu.SelectNextElement();
		screen.PlayClick();
	}
	else if (pressed & CONFIRM)
		return true;

	return false;
}

void GameApp::Update(unsigned pressed, int ms)
{
	menuMs += ms;

	switch (gameMode)
	{
	case GM_Logo:
		logoMs += ms;
		if (logoMs > LOGO_MS)
			gameMode = GM_SelectLanguage;
		break;

	case GM_SelectLanguage:
	{
		bool chosen = UpdateMenu(selectLanguageMenu, pressed);
		Resources::SetCurrentIndex(selectLanguageMenu.GetSelectedElementIndex());

		if (chosen)
		{
			const Resources& text = Resources::GetCurrent();
			mainMenu.MenuItems = { text.mainMenuNewGame, text.mainMenuAbout };
			gameMode = GM_MainMenu;
		}
		break;
	}

	case GM_MainMenu:
		if (UpdateMenu(mainMenu, pressed))
		{
			if (mainMenu.GetSelectedElementIndex() == 0)
				NewGame();
			else
				ShowAbout();
		}
		break;

	case GM_Game:
		if (GameEngine::Update(ms))
			screen.PlayClick();

		if (GameEngine::IsUserWin())
		{
			if (!GameEngine::IsSliding())		// let the last tile reach its place
				gameMode = GM_Win;
		}
		else if (pressed & PSP_CTRL_LEFT)
			GameEngine::MoveLeft();
		else if (pressed & PSP_CTRL_RIGHT)
			GameEngine::MoveRight();
		else if (pressed & PSP_CTRL_UP)
			GameEngine::MoveUp();
		else if (pressed & PSP_CTRL_DOWN)
			GameEngine::MoveDown();
		else if (pressed & CONFIRM)
		{
			pauseMenu = { };		// "Continue" first
			const Resources& text = Resources::GetCurrent();
			pauseMenu.MenuItems = { text.pauseMenuContinue, text.pauseMenuRestart, text.pauseMenuAbout };
			gameMode = GM_Pause;		// the clock stands: only GM_Game updates the engine
		}
		break;

	case GM_Pause:
		if (UpdateMenu(pauseMenu, pressed))
		{
			switch (pauseMenu.GetSelectedElementIndex())
			{
			case 0: gameMode = GM_Game; break;
			case 1: NewGame(); break;
			case 2: ShowAbout(); break;
			}
		}
		break;

	case GM_Win:
		if (pressed & (PSP_CTRL_CIRCLE | PSP_CTRL_START))
			NewGame();
		else if (pressed & PSP_CTRL_CROSS)
			gameMode = GM_MainMenu;
		break;

	case GM_About:
		if (pressed & CONFIRM)
			gameMode = prevGameMode;
		break;
	}
}

void GameApp::Render()
{
	screen.Draw(gameMode == GM_Logo ? logo : background, 0, 0);

	switch (gameMode)
	{
	case GM_Logo: break;
	case GM_SelectLanguage: RenderMenu(selectLanguageMenu); break;
	case GM_MainMenu: RenderMenu(mainMenu); break;
	case GM_Game: RenderGame(); break;
	case GM_Pause: RenderMenu(pauseMenu); break;
	case GM_Win: RenderWin(); break;
	case GM_About: RenderAbout(); break;
	}

	screen.Present();
}

void GameApp::RenderButtons(const std::string& cross, const std::string& circle)
{
	screen.Print(cross, 140, 254, Align::Left, false);
	screen.Print(circle, 340, 254, Align::Right, false);
}

void GameApp::RenderMenu(const GameMenu& menu)
{
	const std::string& select = Resources::GetCurrent().buttonSelect;
	RenderButtons(select, select);

	int phase = menuMs / 20 % 36;		// the selected line swings 9 pixels to each side
	int swing = abs(phase - 18) - 9;

	for (int index = 0; index < (int)menu.MenuItems.size(); index++)
	{
		bool selected = index == menu.GetSelectedElementIndex();
		screen.Print(menu.MenuItems[index], 240 + (selected ? swing : 0), 28 + index * 40, Align::Center, true, selected ? 255 : 128);
	}
}

void GameApp::RenderGame()
{
	const int size = GameEngine::TILE_SIZE;

	for (int index = 1; index < 16; index++)
	{
		const GameEngine::TileItem& tile = GameEngine::Tiles[index];
		SDL_Rect part = { (index - 1) % 4 * size, (index - 1) / 4 * size, size, size };
		screen.Draw(tiles, part, FIELD_X + tile.X * size + tile.XOffset, FIELD_Y + tile.Y * size + tile.YOffset);
	}

	const std::string& pause = Resources::GetCurrent().buttonPause;
	RenderButtons(pause, pause);

	char text[20];
	int seconds = GameEngine::GetElapsedSeconds();
	snprintf(text, sizeof text, "%02d:%02d", seconds / 60, seconds % 60);
	screen.Print(text, 380, 6, Align::Left, true);
	snprintf(text, sizeof text, "%02d", GameEngine::GetMoveCount());
	screen.Print(text, 380, 46, Align::Left, true);
}

void GameApp::RenderWin()
{
	const Resources& text = Resources::GetCurrent();
	RenderButtons(text.buttonMenu, text.buttonNewGame);

	int y = 28;

	for (const std::string& line : text.congratulationStrings)
	{
		screen.Print(line, 240, y, Align::Center, true);
		y += 40;
	}

	char number[20];
	int seconds = GameEngine::GetElapsedSeconds();
	snprintf(number, sizeof number, "%02d:%02d", seconds / 60, seconds % 60);
	screen.Print(number, 240, y, Align::Center, true);
	snprintf(number, sizeof number, "%d", GameEngine::GetMoveCount());
	screen.Print(number, 240, y + 40, Align::Center, true);
}

void GameApp::RenderAbout()
{
	const Resources& text = Resources::GetCurrent();
	RenderButtons(text.buttonExit, text.buttonExit);

	for (int index = 0; index < (int)text.aboutStrings.size(); index++)
		screen.Print(text.aboutStrings[index], 240, 28 + index * 20, Align::Center, false);
}
