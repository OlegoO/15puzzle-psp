#include "Resources.h"

vector<Resources> Resources::Available;
int Resources::currentIndex = 0;

Resources::Resources(void)
{
}

Resources::~Resources(void)
{
}

void Resources::SetCurrentIndex(int index)
{
	Resources::currentIndex = index;
}

int Resources::GetCurrentIndex()
{
	return Resources::currentIndex;
}


const Resources& Resources::GetCurrent()
{
	return Available[Resources::currentIndex];
}

void Resources::Init()
{
	Resources english;
	english.languageName = "English";
	english.buttonSelect = "Select";
	english.buttonMenu = "Menu";
	english.buttonNewGame = "New Game";
	english.buttonPause = "Pause";
	english.buttonExit = "Exit";

	english.mainMenuNewGame = "New Game";
	english.mainMenuRecords = "Records";
	english.mainMenuAbout = "About";

	english.pauseMenuContinue = "Continue";
	english.pauseMenuRestart = "Restart";
	english.pauseMenuRecords = "Records";
	english.pauseMenuAbout = "About";

	english.congratulationStrings.push_back("Congratulations");
	english.congratulationStrings.push_back("You Win!!!");

	english.aboutStrings.push_back("The object of the puzzle");
	english.aboutStrings.push_back("");
	english.aboutStrings.push_back("Place the tiles in order from");
	english.aboutStrings.push_back("1 to 15 by making sliding moves"); 
	english.aboutStrings.push_back("that use the empty space."); 

	Resources russian;
	russian.languageName = "Русский";
	russian.buttonSelect = "Выбрать";
	russian.buttonMenu = "Меню";
	russian.buttonNewGame = "Новая игра";

	russian.buttonPause = "Пауза";

	russian.buttonExit = "Выход";
	russian.mainMenuNewGame = "Новая игра";
	russian.mainMenuRecords = "Рекорды";
	russian.mainMenuAbout = "Об игре";

	russian.pauseMenuContinue = "Продолжить";
	russian.pauseMenuRestart = "Начать заново";
	russian.pauseMenuRecords = "Рекорды";
	russian.pauseMenuAbout = "Об игре";

	russian.congratulationStrings.push_back("Поздравляю");
	russian.congratulationStrings.push_back("Вы выйграли!!!");

	russian.aboutStrings.push_back("Цель игры");
	russian.aboutStrings.push_back("");
	russian.aboutStrings.push_back("Перемещая костяшки по коробке");
	russian.aboutStrings.push_back("добиться упорядочивания их по");
	russian.aboutStrings.push_back("номерам от 1 до 15.");

	Resources::Available.push_back(russian);
	Resources::Available.push_back(english);
}
