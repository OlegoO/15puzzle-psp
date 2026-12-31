#include "Resources.h"

int Resources::currentIndex = 0;

const std::vector<Resources> Resources::Available =
{
	{
		"Русский",
		"Выбрать", "Меню", "Новая игра", "Пауза", "Выход",
		"Новая игра", "Об игре",
		"Продолжить", "Начать заново", "Об игре",
		{ "Поздравляю", "Вы выиграли!!!" },
		{
			"Цель игры",
			"",
			"Перемещая костяшки по коробке",
			"добиться упорядочивания их по",
			"номерам от 1 до 15.",
		},
	},
	{
		"English",
		"Select", "Menu", "New Game", "Pause", "Exit",
		"New Game", "About",
		"Continue", "Restart", "About",
		{ "Congratulations", "You Win!!!" },
		{
			"The object of the puzzle",
			"",
			"Place the tiles in order from",
			"1 to 15 by making sliding moves",
			"that use the empty space.",
		},
	},
};
