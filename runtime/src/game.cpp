// BismIllahIRRahmaanIRRaheem
/* game lifecycle callback dispatch */

#include <runtime/game.h>

namespace scythe {
	static GameStartCallback g_GameStartCallback = NULL;
	static GameUpdateCallback g_GameUpdateCallback = NULL;
	static GameEndCallback g_GameEndCallback = NULL;

	void SetGameLifecycleCallbacks(GameStartCallback aStart, GameUpdateCallback aUpdate, GameEndCallback aEnd)
	{
		g_GameStartCallback = aStart;
		g_GameUpdateCallback = aUpdate;
		g_GameEndCallback = aEnd;
	}
}

void start_game()
{
	if (scythe::g_GameStartCallback) {
		scythe::g_GameStartCallback();
	}
}

bool update_game()
{
	return !scythe::g_GameUpdateCallback || scythe::g_GameUpdateCallback();
}

void end_game()
{
	if (scythe::g_GameEndCallback) {
		scythe::g_GameEndCallback();
	}
}
