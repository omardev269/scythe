// BismIllahIRRahmaanIRRaheem

#include <root/game_exposers.h>
#include <root/profiling.h>
#include <core/debug.h>
#include <core/time.h>

void game_start() 
{

}

// true to continue the game and false to terminate
bool game_update()
{

	return !sc_window_should_close(scythe::g_hMainWindow);
}

void game_end()
{

}