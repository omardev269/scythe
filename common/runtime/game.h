// BismIllahIRRahmaanIRRaheem
/* game lifecycle declarations */

#ifndef SC_RUNTIME_GAME_H
#define SC_RUNTIME_GAME_H
#include <core/core.h>
namespace scythe {
	typedef void (*GameStartCallback)();
	typedef bool (*GameUpdateCallback)();
	typedef void (*GameEndCallback)();
	void SetGameLifecycleCallbacks(GameStartCallback aStart, GameUpdateCallback aUpdate, GameEndCallback aEnd);
}
void start_game();
bool update_game();
void end_game();
#endif // !SC_RUNTIME_GAME_H
