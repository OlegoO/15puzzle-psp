#include "Screen.h"

#include <SDL_image.h>

static const int BIG_BASELINE = 34, SMALL_BASELINE = 14;
static const SDL_Color GOLD = { 232, 183, 15, 255 };

// font.ttf keeps its Russian letters in the places of Windows-1251 codes, where Unicode has À..ÿ.
static std::string ToFont(const std::string& utf8)
{
	std::string out;

	for (size_t i = 0; i < utf8.size(); i++)
	{
		unsigned char c = utf8[i];

		if ((c == 0xD0 || c == 0xD1) && i + 1 < utf8.size())
		{
			int code = (c & 0x1F) << 6 | (utf8[++i] & 0x3F);
			code = code == 0x401 ? 0xA8 : code == 0x451 ? 0xB8 : code - 0x410 + 0xC0;
			out += (char)(0xC0 | code >> 6);
			out += (char)(0x80 | (code & 0x3F));
		}
		else
			out += (char)c;
	}

	return out;
}

// SDL_ttf makes a taller picture for tall letters, so the line is placed by its baseline: the highest ink row plus the highest letter.
static int FindBaseline(TTF_Font* font, const std::string& utf8, const SDL_Surface* surface)
{
	int top = 0, highest = 0;
	const Uint32* pixels = (const Uint32*)surface->pixels;

	while (top < surface->h - 1)
	{
		const Uint32* row = pixels + top * surface->pitch / 4;
		int x = 0;

		while (x < surface->w && !(row[x] >> 24)) x++;

		if (x < surface->w)
			break;

		top++;
	}

	for (size_t i = 0; i < utf8.size(); i++)
	{
		int code = (unsigned char)utf8[i], maxY = 0;

		if (code >= 0xC0 && i + 1 < utf8.size())
			code = (code & 0x1F) << 6 | (utf8[++i] & 0x3F);

		TTF_GlyphMetrics(font, code, nullptr, nullptr, nullptr, &maxY, nullptr);
		highest = SDL_max(highest, maxY);
	}

	return top + highest;
}

bool Screen::Open()
{
	SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "nearest");		// everything is drawn 1:1

	if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) < 0 || TTF_Init() < 0 || !(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG))
		return false;

	window = SDL_CreateWindow("15 Puzzle", 0, 0, WIDTH, HEIGHT, 0);
	renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
	bigFont = TTF_OpenFont("Res/font.ttf", 34);
	smallFont = TTF_OpenFont("Res/font.ttf", 14);

	SDL_AudioSpec spec;

	if (SDL_LoadWAV("Res/click.wav", &spec, &click, &clickSize))
	{
		audio = SDL_OpenAudioDevice(nullptr, 0, &spec, nullptr, 0);
		SDL_PauseAudioDevice(audio, 0);
	}

	return renderer && bigFont && smallFont;		// the game goes on without sound
}

void Screen::Close()
{
	ClearLabels();
	SDL_CloseAudioDevice(audio);
	SDL_FreeWAV(click);
	if (smallFont) TTF_CloseFont(smallFont);
	if (bigFont) TTF_CloseFont(bigFont);
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	IMG_Quit();
	TTF_Quit();
	SDL_Quit();
}

SDL_Texture* Screen::LoadPicture(const char* path)
{
	return IMG_LoadTexture(renderer, path);
}

void Screen::Draw(SDL_Texture* picture, int x, int y)
{
	Draw(picture, { 0, 0, WIDTH, HEIGHT }, x, y);
}

void Screen::Draw(SDL_Texture* picture, const SDL_Rect& part, int x, int y)
{
	SDL_Rect to = { x, y, part.w, part.h };
	SDL_RenderCopy(renderer, picture, &part, &to);
}

void Screen::Print(const std::string& text, int x, int y, Align align, bool big, int alpha)
{
	if (text.empty())
		return;

	std::string key = (big ? "B" : "s") + text;
	auto found = labels.find(key);

	if (found == labels.end())
	{
		if (labels.size() >= 48)		// the clock makes a new label every second
			ClearLabels();

		TTF_Font* font = big ? bigFont : smallFont;
		std::string letters = ToFont(text);
		SDL_Surface* drawn = TTF_RenderUTF8_Blended(font, letters.c_str(), GOLD);

		if (!drawn)
			return;

		// 32 bits by hand: SDL picks 16-bit textures for this format on the PSP and the colour drifts
		SDL_Surface* surface = SDL_ConvertSurfaceFormat(drawn, SDL_PIXELFORMAT_ABGR8888, 0);
		SDL_FreeSurface(drawn);

		if (!surface)
			return;

		Label made = { SDL_CreateTextureFromSurface(renderer, surface), surface->w, surface->h, FindBaseline(font, letters, surface) };
		SDL_SetTextureBlendMode(made.texture, SDL_BLENDMODE_BLEND);
		found = labels.insert({ key, made }).first;
		SDL_FreeSurface(surface);
	}

	const Label& label = found->second;
	SDL_Rect to = { x, y + (big ? BIG_BASELINE : SMALL_BASELINE) - label.baseline, label.width, label.height };

	if (align == Align::Center)
		to.x -= label.width / 2;
	else if (align == Align::Right)
		to.x -= label.width;

	SDL_SetTextureAlphaMod(label.texture, alpha);
	SDL_RenderCopy(renderer, label.texture, nullptr, &to);
}

void Screen::Present()
{
	SDL_RenderPresent(renderer);
}

void Screen::PlayClick()
{
	if (!audio)
		return;

	SDL_ClearQueuedAudio(audio);
	SDL_QueueAudio(audio, click, clickSize);
}

void Screen::ClearLabels()
{
	for (auto& label : labels)
		SDL_DestroyTexture(label.second.texture);

	labels.clear();
}
