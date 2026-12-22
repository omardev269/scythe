// BismIllahIRRahmaanIRRaheem
#pragma once
#include <graphics/IGraphicsDevice.h>
#ifdef SC_ALLOW_D3D11
#include <core/d3d11.h>
namespace scythe
{
	struct D3D11GraphicsDevice : IGraphicsDevice
	{
		bool Create() override;
		void BeginFrame() override;
		void EndFrame() override;
		void Dismiss() override;
	};
}
#endif // SC_ALLOW_D3D11