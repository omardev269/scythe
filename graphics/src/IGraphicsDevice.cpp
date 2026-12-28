// BismIllahIRRahmaanIRRaheem
#include <graphics/IGraphicsDevice.h>
#ifdef SC_ALLOW_D3D11
#include "d3d11_graphics_device.h"
#endif // SC_ALLOW_D3D11

void scythe::CreateGraphicsDevice(IGraphicsDevice*& oiGraphicsDevice, SC_HWINDOW ahWindow)
{
#ifdef SC_ALLOW_D3D11
	IGraphicsDevice* i_OutputGraphicsDevice = new D3D11GraphicsDevice;
	if (!i_OutputGraphicsDevice->Create(ahWindow))
	{
		oiGraphicsDevice = NULL; /* failure */
	}
	else
	{
		oiGraphicsDevice = i_OutputGraphicsDevice;
	}
#else
	// no suitable backend
	oiGraphicsDevice = NULL;
#endif // SC_ALLOW_D3D11
}
