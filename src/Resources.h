#pragma once

#include <string>
#include <vector>

// All texts of one language, UTF-8.
struct Resources
{
	std::string languageName;

	std::string buttonSelect;
	std::string buttonMenu;
	std::string buttonNewGame;
	std::string buttonPause;
	std::string buttonExit;

	std::string mainMenuNewGame;
	std::string mainMenuAbout;

	std::string pauseMenuContinue;
	std::string pauseMenuRestart;
	std::string pauseMenuAbout;

	std::vector<std::string> congratulationStrings;
	std::vector<std::string> aboutStrings;

	static const std::vector<Resources> Available;

	static const Resources& GetCurrent() { return Available[currentIndex]; }
	static void SetCurrentIndex(int index) { currentIndex = index; }

private:
	static int currentIndex;
};
