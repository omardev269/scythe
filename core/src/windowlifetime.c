// BismIllahIRRahmaanIRRaheem
/* window lifetime stuff */

#include <SDL3/SDL.h>
void sc_windowing_start() 
{
	SDL_Init(SDL_INIT_VIDEO);
}

void sc_windowing_end() 
{
	SDL_Quit();
}