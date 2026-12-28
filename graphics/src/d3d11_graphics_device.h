// BismIllahIRRahmaanIRRaheem
#pragma once
#include <graphics/IGraphicsDevice.h>
#ifdef SC_ALLOW_D3D11
#include <core/d3d11.h>
namespace scythe
{
	struct D3D11GraphicsDevice : IGraphicsDevice
	{
		// -- Direct3D11 interfaces
		ID3D11Device* i_Device;
		ID3D11DeviceContext* i_Context;
		// -- Other Direct3D11 variables
		HMODULE h_Direct3d11;
		D3D_FEATURE_LEVEL m_FeatureLevel;
		// -- DXGI interfaces
		IDXGIDevice* i_DxgiDevice;
		IDXGIAdapter* i_DxgiAdapter;
		IDXGIFactory* i_DxgiFactory;
		IDXGISwapChain* i_DxgiSwapChain;
		bool Create(SC_HWINDOW ahWindow) override;
		void BeginFrame() override;
		void EndFrame() override;
		void Dismiss() override;
	};
}
#endif // SC_ALLOW_D3D11