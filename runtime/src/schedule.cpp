// BismIllahIRRahmaanIRRaheem
/* engine runtime progression manager */

#include <core/core.h>
#include <core/window.h>
#include <core/corertdebug.h>
#include <graphics/IGraphicsDevice.h>
#include <runtime/exposition.h>
#include <runtime/game.h>
#include "timeint.h"
#include <core/stdlib.h>

enum { SC_RUNTIME_EXIT_FAILURE = 0xD };

namespace scythe {
	Window* g_pWindow = NULL;
	IGraphicsDevice* g_iGraphicsDevice = NULL;
	largefloat g_DeltaTime = 0;
}

// declarations
extern "C" {
	void sc_engine_start();
	void sc_engine_end();
}

int scythe_schedule()
{
	int m_ExitCode = 0;
	bool m_GameStarted = false;
	bool m_TimeStarted;
	largefloat m_LastTime = 0;
	sc_engine_start();
	m_TimeStarted = sc_init_time();
	if (m_TimeStarted) {
		m_LastTime = sc_get_time_not_since_engine_startup();
	}
	else {
		SC_SMART_CHECK(false, "Time subsystem initialization failed");
		m_ExitCode = SC_RUNTIME_EXIT_FAILURE;
	}
	scythe::g_DeltaTime = 0;
	if (!m_ExitCode) {
		scythe::g_pWindow = (scythe::Window*)sc_alloc(sizeof(scythe::Window));
	}
	if (!m_ExitCode && !scythe::g_pWindow) {
		SC_SMART_CHECK(false, "Window allocation failed");
		m_ExitCode = SC_RUNTIME_EXIT_FAILURE;
	}
	if (scythe::g_pWindow && !scythe::g_pWindow->Create("AlhamdullIllah!", 800, 600)) {
		SC_SMART_CHECK(false, "Window creation failed");
		m_ExitCode = SC_RUNTIME_EXIT_FAILURE;
	}
	system("pause");
	if (scythe::g_pWindow && !m_ExitCode) {
		scythe::CreateGraphicsDevice(scythe::g_iGraphicsDevice, scythe::g_pWindow);
		if (!scythe::g_iGraphicsDevice) {
			SC_SMART_CHECK(false, "Graphics device creation failed");
			m_ExitCode = SC_RUNTIME_EXIT_FAILURE;
		}
	}
	if (scythe::g_pWindow && scythe::g_iGraphicsDevice && !m_ExitCode) {
		m_GameStarted = true;
		start_game();
		while (true) {
			scythe::g_pWindow->BeginFrame();
			scythe::g_iGraphicsDevice->BeginFrame();
			if (!update_game()) {
				break;
			}
			scythe::g_iGraphicsDevice->EndFrame();
			scythe::g_pWindow->EndFrame();
			largefloat m_CurrentTime = sc_get_time_not_since_engine_startup();
			scythe::g_DeltaTime = m_CurrentTime - m_LastTime;
			m_LastTime = m_CurrentTime;
		}
	}
	if (m_GameStarted) {
		end_game();
	}
	if (scythe::g_iGraphicsDevice) {
		scythe::g_iGraphicsDevice->Dismiss();
		scythe::g_iGraphicsDevice = NULL;
	}
	if (scythe::g_pWindow) {
		scythe::g_pWindow->Dismiss();
		scythe::g_pWindow = NULL;
	}
	if (m_TimeStarted) {
		sc_deinit_time();
	}
	sc_engine_end();
	return m_ExitCode;
}
