/*
Copyright (C) 2009-2026 Parallel Realities

This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; either version 2
of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

See the GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program; if not, write to the Free Software
Foundation, 51 Franklin Street, Suite 500, Boston, MA 02110-1335, USA.
*/

#include "headers.h"

#include "audio/audio.h"
#include "graphics/texture_cache.h"
#include "init.h"
#include "medal.h"
#include "system/load_save.h"
#include "system/pak.h"
#include "system/random.h"
#include "system/record.h"
#include "system/resources.h"

extern Game game;

static int countJoysticks(void)
{
	int count = 0;

	SDL_free(SDL_GetJoysticks(&count));

	return count;
}

static SDL_Joystick *openJoystick(int index)
{
	int count = 0;
	SDL_JoystickID *ids = SDL_GetJoysticks(&count);
	SDL_Joystick *joystick = ids && index < count ? SDL_OpenJoystick(ids[index]) : NULL;

	SDL_free(ids);

	return joystick;
}

void init(char *title, int joystickNum)
{
	int joysticks, buttons;
	long windowFlags;

	windowFlags = 0;


	/* Set up the home directory */

	setupUserHomeDirectory();

	/* Initialise SDL Video and Audio */

	if (SDL_Init(SDL_INIT_VIDEO|SDL_INIT_JOYSTICK|SDL_INIT_AUDIO) < 0)
	{
		printf("Could not initialize SDL: %s\n", SDL_GetError());

		cleanup(1);
	}

	/* Initialise SDL_TTF */

	if (TTF_Init() < 0)
	{
		printf("Couldn't initialize SDL TTF: %s\n", SDL_GetError());

		cleanup(1);
	}

	/* Load the settings */

	loadConfig();

	if (game.fullscreen == TRUE)
	{
		windowFlags |= SDL_WINDOW_FULLSCREEN;
	}

	/* Open a screen */

	game.window = CompatCreateWindow(title, SCREEN_WIDTH, SCREEN_HEIGHT, 0, windowFlags);

	if (game.window == NULL)
	{
		printf("Couldn't set screen mode to %d x %d: %s\n", SCREEN_WIDTH, SCREEN_HEIGHT, SDL_GetError());

		cleanup(1);
	}

	if (game.audio == TRUE)
	{
		initAudio();
	}

	joysticks = game.disableJoystick == TRUE ? 0 : countJoysticks();

	if (joysticks > 0 && (joystickNum < 0 || joystickNum >= joysticks))
	{
		printf("Joystick %d is not a valid joystick. Joysticks will be disabled\n", joystickNum);

		joysticks = 0;
	}

	buttons = 0;

	if (joysticks > 0)
	{
		printf("Found %d joysticks. Opening Joystick #%d\n", joysticks, joystickNum);

		game.joystick = openJoystick(joystickNum);

		buttons = SDL_GetNumJoystickButtons(game.joystick);

		printf("Joystick has %d buttons\n", buttons);

		printf("Joystick has %d axes\n", SDL_GetNumJoystickAxes(game.joystick));
	}

	

	

	/* Init the renderers */

	game.renderer = SDL_CreateRenderer(game.window, NULL);

	if (game.renderer == NULL)
	{
		game.renderer = SDL_CreateRenderer(game.window, "software");
	}

	if (game.renderer == NULL)
	{
		printf("Couldn't create a renderer: %s\n", SDL_GetError());

		cleanup(1);
	}

	SDL_SetDefaultTextureScaleMode(game.renderer, SDL_SCALEMODE_LINEAR);

	/* full screen keeps the game's shape */
	SDL_SetRenderLogicalPresentation(game.renderer, SCREEN_WIDTH, SCREEN_HEIGHT, SDL_LOGICAL_PRESENTATION_LETTERBOX);

	/* Enable blending */

	SDL_SetRenderDrawBlendMode(game.renderer, SDL_BLENDMODE_BLEND);

	
	

	/* Hide the cursor */

	SDL_HideCursor();

	/* Set the prandom seed */

	setSeed(time(NULL));

	/* Initalise the texture cache */
	initTextureCache();

	/* Init the PAK file */

	initPakFile();

	/* Init the medals */

	initMedals();
}

void toggleFullScreen()
{
	long fullScreen = SDL_GetWindowFlags(game.window) & SDL_WINDOW_FULLSCREEN;

	fullScreen ^= SDL_WINDOW_FULLSCREEN;

	SDL_SetWindowFullscreen(game.window, fullScreen);
}

void addJoystick(int joystickNum)
{
	int buttons = 0;
	
	printf("Detected joystick\n");

	if (joystickNum == 0)
	{
		printf("Opening Joystick #%d\n", joystickNum);

		game.joystick = openJoystick(joystickNum);

		buttons = SDL_GetNumJoystickButtons(game.joystick);

		printf("Joystick has %d buttons\n", buttons);

		printf("Joystick has %d axes\n", SDL_GetNumJoystickAxes(game.joystick));
	}
}

int removeJoystick(int joystickNum)
{
	printf("Joystick removed\n");

	if (joystickNum == 0 && game.joystick != NULL)
	{
		printf("Closing joystick #%d\n", joystickNum);
		
		SDL_CloseJoystick(game.joystick);
		
		game.joystick = NULL;
		
		return TRUE;
	}
	
	return FALSE;
}

void cleanup(int exitCode)
{
	float fps;

	game.endTicks = SDL_GetTicks();

	fps = game.frames;

	fps /= (game.endTicks - game.startTicks);

	fps *= 1000;

	#if DEV == 1
		printf("%d frames in %ld milliseconds (%.2f fps)\n", game.frames, (game.endTicks - game.startTicks), fps);
	#endif

	/* Stop the replay data */

	flushBuffer(game.gameType);

	/* Save the settings */

	if (game.status != IN_EDITOR)
	{
		saveConfig();
	}

	/* Save on exit */

	if (game.saveOnExit == TRUE)
	{
		saveGame(-1);
	}

	/* Free the medal queue */

	freeMedalQueue();

	/* Free the Resources */

	freeAllResources();

	/* Close SDL_TTF */

	TTF_Quit();

	/* Close the mixer */

	Mix_CloseAudio();

	/* Close the joystick */

	if (game.joystick != NULL)
	{
		SDL_CloseJoystick(game.joystick);
	}

	printf("Exiting\n");

	/* Shut down SDL */

	SDL_DestroyRenderer(game.renderer);

	SDL_DestroyWindow(game.window);

	SDL_Quit();
	
	exit(exitCode);
}

void quitGame()
{
	cleanup(0);
}
