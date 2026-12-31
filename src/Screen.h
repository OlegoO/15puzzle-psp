#pragma once

#include <SDL.h>
#include <SDL_ttf.h>

#include <map>
#include <string>

enum class Align { Left, Center, Right };

// Pictures, text and the click sound on top of SDL2.
class Screen
{
public:
	static constexpr int WIDTH = 480;
	static constexpr int HEIGHT = 272;

	bool Open();
	void Close();

	SDL_Texture* LoadPicture(const char* path);
	void Draw(SDL_Texture* picture, int x, int y);
	void Draw(SDL_Texture* picture, const SDL_Rect& part, int x, int y);
	void Print(const std::string& text, int x, int y, Align align, bool big, int alpha = 255);
	void Present();

	void PlayClick();

private:
	struct Label
	{
		SDL_Texture* texture;
		int width;
		int height;
		int baseline;		// from the top of the texture
	};

	SDL_Window* window = nullptr;
	SDL_Renderer* renderer = nullptr;
	TTF_Font* bigFont = nullptr;
	TTF_Font* smallFont = nullptr;
	std::map<std::string, Label> labels;

	SDL_AudioDeviceID audio = 0;
	Uint8* click = nullptr;
	Uint32 clickSize = 0;

	void ClearLabels();
};
