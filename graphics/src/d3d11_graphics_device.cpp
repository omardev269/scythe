// BismIllahIRRahmaanIRRaheem
#include "d3d11_graphics_device.h"
#ifdef SC_ALLOW_D3D11
#include <core/win32_debug.h>
bool scythe::D3D11GraphicsDevice::Create(SC_HWINDOW ahWindow)
{
	
	return true; /* succeeded */
}

void scythe::D3D11GraphicsDevice::BeginFrame()
{
}

void scythe::D3D11GraphicsDevice::EndFrame()
{
}

void scythe::D3D11GraphicsDevice::Dismiss()
{
	delete this;
}
#endif // SC_ALLOW_D3D11