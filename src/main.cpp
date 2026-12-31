// 15 Puzzle for the Sony PSP. The 2009 version was built on JGE++ by James Hui (Dr.Watson), this one on SDL2.
#include <SDL.h>
#include <pspctrl.h>

#include "GameApp.h"

static GameApp app;

int main(int, char*[])
{
	if (!app.Create())
	{
		SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "15 Puzzle", SDL_GetError(), nullptr);
		return 1;
	}

	unsigned held = ~0u;		// a button still held from the console menu is not a press
	Uint32 last = SDL_GetTicks();

	for (bool running = true; running;)
	{
		SDL_Event event;

		while (SDL_PollEvent(&event))
			running = running && event.type != SDL_QUIT;

		SceCtrlData pad;
		sceCtrlPeekBufferPositive(&pad, 1);
		Uint32 now = SDL_GetTicks();
		app.Update(pad.Buttons & ~held, SDL_min(now - last, 100u));		// waking from sleep is not play time
		app.Render();
		held = pad.Buttons;
		last = now;
	}

	app.Destroy();
	return 0;
}
