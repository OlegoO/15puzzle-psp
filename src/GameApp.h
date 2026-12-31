#pragma once

#include "GameMenu.h"
#include "Screen.h"

enum GameMode
{
	GM_Logo = 0,
	GM_SelectLanguage = 1,
	GM_MainMenu = 2,
	GM_Game = 3,
	GM_Pause = 4,
	GM_Win = 5,
	GM_About = 6,
};

extern "C" GameMode gameMode;		// the screen on show; a plain name for tests/e2e.mjs

class GameApp
{
public:
	bool Create();
	void Destroy();
	void Update(unsigned pressed, int ms);		// pressed: PSP_CTRL_* bits that went down in this frame
	void Render();

private:
	Screen screen;
	SDL_Texture* logo = nullptr;
	SDL_Texture* background = nullptr;
	SDL_Texture* tiles = nullptr;

	GameMenu selectLanguageMenu;
	GameMenu mainMenu;
	GameMenu pauseMenu;

	GameMode prevGameMode = GM_MainMenu;
	int logoMs = 0;
	int menuMs = 0;

	bool UpdateMenu(GameMenu& menu, unsigned pressed);
	void NewGame();
	void ShowAbout();

	void RenderButtons(const std::string& cross, const std::string& circle);
	void RenderMenu(const GameMenu& menu);
	void RenderGame();
	void RenderWin();
	void RenderAbout();
};
