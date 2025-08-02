#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "SDL.h"

//this for the window setup idk he just did it
typedef struct{
	SDL_Window* window;
}sdl_t;

typedef struct{
	uint32_t window_height;
	uint32_t window_width;
}config_t;

bool init_sdl(sdl_t* sdl, const config_t config){
	if(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_AUDIO|SDL_INIT_TIMER) != 0){
		SDL_Log("Could not init: %s\n", SDL_GetError());
		return false;
	}

	sdl->window = SDL_CreateWindow("Chip8_Emu", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, config.window_width, config.window_height, 0);
	if(!sdl->window){
		SDL_Log("SDL couldnt init window: %s\n", SDL_GetError());
		return false;
	}

	return true;
}

//setup initial emu configs from passed in arguments
bool set_config_from_args(config_t* config, const int argc, char** argv){
	//here we set defaults(tf did i do blud)
	*config = (config_t){
		.window_height = 32,
		.window_width = 64
	};

	for(int i = 1; i < argc; i++){
		(void)argv[i];//WHAT THE HELLLL
	}
	return true;
}

void final_cleanup(sdl_t* sdl){
	SDL_DestroyWindow(sdl->window);
	SDL_Quit();
}

int main(int argc, char **argv)
{	
	sdl_t sdl = {0};//what is this blud
	config_t config = {0};		
	if(!set_config_from_args(&config, argc, argv)) exit(EXIT_FAILURE);
	if(!init_sdl(&sdl, config)) exit(EXIT_FAILURE);
	final_cleanup(&sdl);
	return 0;
}
