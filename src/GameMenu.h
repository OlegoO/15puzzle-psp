#pragma once

#include <string>
#include <vector>

class GameMenu
{
private:
	int selectedElementIndex = 0;

public:
	std::vector<std::string> MenuItems;

	int GetSelectedElementIndex() const
	{
		return selectedElementIndex;
	}

	void SelectNextElement()
	{
		selectedElementIndex = (selectedElementIndex + 1) % (int)MenuItems.size();
	}

	void SelectPrevElement()
	{
		selectedElementIndex = (selectedElementIndex + (int)MenuItems.size() - 1) % (int)MenuItems.size();
	}
};
