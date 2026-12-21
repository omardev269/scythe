// BismIllahIRRahmaanIRRaheem
#include <core/memory.h>
#include <core/window.h>
#include <core/debug.h>
SC_C_CODE_START
void sc_alloc_c_start();
void sc_alloc_c_end();
SC_C_CODE_STOP

static void Here() {
	SC_LOG("AlhamdullIllah!");
}

int main(int argc, char** argv) {
	sc_alloc_c_start();
	SC_WINDOW_DESC m_WindowDesc = {};
	m_WindowDesc.Borderless = false;
	m_WindowDesc.Resizable = true;
	m_WindowDesc.Title = "AlhamdullIllah!";
	m_WindowDesc.Width = 800;
	m_WindowDesc.Height = 600;
	SC_HWINDOW h_Window = sc_window_create(&m_WindowDesc);
	while (true) {
		sc_window_begin_frame(h_Window);
		if (sc_window_should_close(h_Window)) {
			break;
		}
	}
	sc_window_destroy(h_Window);
	sc_alloc_c_end();
	return 0;
}