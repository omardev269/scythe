// BismIllahIRRahmaanIRRaheem

#include <root/graphics.h>
#include <graphics/IGraphicsDevice.h>
#include <core/debug.h>
#include <root/game_exposers.h>

void sc_graphics_start()
{
	scythe::CreateGraphicsDevice(scythe::g_iGraphicsDevice, scythe::g_hMainWindow);
	SC_ASSERT0(scythe::g_iGraphicsDevice);
}

void sc_graphics_begin_frame()
{
	scythe::g_iGraphicsDevice->BeginFrame();
}

void sc_graphics_end_frame()
{
	scythe::g_iGraphicsDevice->EndFrame();
}

void sc_graphics_end()
{
	scythe::g_iGraphicsDevice->Dismiss();
}
