// BismIllahIRRahmaanIRRaheem
/* engine entrypoint */

#include <stdio.h>
#include <core/core.h>
#include <core/window.h>
#include <graphics/IDevice.h>

int main(int argc, char** argv) {
	sc_engine_start();
	scythe::Window* p_Window = (scythe::Window*)sc_alloc(sizeof(scythe::Window));
	p_Window->Create("AlhamdullIllah!", 800, 600);
	scythe::IDevice* i_GraphicsDevice = NULL;
	scythe::CreateDevice(i_GraphicsDevice, p_Window);
	if (!i_GraphicsDevice) {
		return 0xD;
	}
	while (!p_Window->ShouldClose()) {
		p_Window->BeginFrame();
		p_Window->EndFrame();
	}
	p_Window->Dismiss();
	i_GraphicsDevice->Dismiss();
	sc_engine_end();
	return 0;
}