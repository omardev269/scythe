// BismIllahIRRahmaanIRRaheem
/* graphics device factory */

#include <graphics/IGraphicsDevice.h>
#ifdef SC_ALLOW_D3D11
#include <d3d11graphicsdevice.h>
#endif // SC_ALLOW_D3D11

void scythe::CreateGraphicsDevice(IGraphicsDevice*& oiGraphicsDevice, scythe::Window* apWindow)
{
	oiGraphicsDevice = NULL;
#ifdef SC_ALLOW_D3D11
	oiGraphicsDevice = new D3D11GraphicsDevice;
	if (!((D3D11GraphicsDevice*)oiGraphicsDevice)->Create(apWindow)) {
		oiGraphicsDevice = NULL;
	}
#endif // SC_ALLOW_D3D11
}
