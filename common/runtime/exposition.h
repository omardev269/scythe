// BismIllahIRRahmaanIRRaheem
/* runtime-wide exposed state */

#ifndef SC_RUNTIME_EXPOSITION_H
#define SC_RUNTIME_EXPOSITION_H
#include <core/window.h>
#include <graphics/IGraphicsDevice.h>
namespace scythe {
	extern Window* g_pWindow;
	extern IGraphicsDevice* g_iGraphicsDevice;
	extern largefloat g_DeltaTime;
}
#endif // !SC_RUNTIME_EXPOSITION_H
