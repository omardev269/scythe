// BismIllahIRRahmaanIRRaheem
#include "d3d11_graphics_device.h"
#ifdef SC_ALLOW_D3D11
bool scythe::D3D11GraphicsDevice::Create()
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
}
#endif // SC_ALLOW_D3D11