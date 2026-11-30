// BismIllahIRRahmaanIRRaheem
/* minimal game lifecycle implementation */

#include <runtime/game.h>
#include <runtime/exposition.h>

void start_game()
{
}

bool update_game()
{
	return !scythe::g_pWindow->ShouldClose();
}

void end_game()
{
}
