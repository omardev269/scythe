// BismIllahIRRahmaanIRRaheem
#include <core/memory.h>
#include <core/window.h>
#include <core/debug.h>
#include <root/game_exposers.h>
#include <root/profiling.h>
#include <root/graphics.h>

SC_C_CODE_START
void sc_alloc_c_start();
void sc_alloc_c_end();
void sc_time_start();
void sc_time_end();
SC_C_CODE_STOP
void game_start();
bool game_update();
void game_end();

int main(int argc, char** argv) {
	sc_alloc_c_start(); /* the most important component of the engine basically */
	sc_time_start();
	sc_profiler_start();
	SC_WINDOW_DESC m_WindowDesc = {};
	m_WindowDesc.Borderless = false;
	m_WindowDesc.Resizable = true;
	m_WindowDesc.Title = "AlhamdullIllah!";
	m_WindowDesc.Width = 800;
	m_WindowDesc.Height = 600;
	SC_HWINDOW h_Window = sc_window_create(&m_WindowDesc);
	scythe::g_hMainWindow = h_Window;
	sc_graphics_start();
	game_start();
	while (true)
	{
		sc_window_begin_frame(h_Window);
		sc_graphics_begin_frame();
		bool m_GameContinuation = game_update();
		sc_graphics_end_frame();
		sc_profiler_end_frame();
		if (!m_GameContinuation)
		{
			break;
		}
	}
	game_end();
	sc_window_destroy(h_Window);
	sc_graphics_end();
	sc_profiler_end();
	sc_time_end();
	sc_alloc_c_end();
	return 0;
}