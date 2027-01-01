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
		ID3D11RenderTargetView* i_RenderTargetView;
		// -- Other Direct3D11 variables
		HMODULE h_Direct3d11;
		D3D_FEATURE_LEVEL m_FeatureLevel;
		bool m_Msaa8xAllowed;
		uint32 m_MsaaQualityLevel8;
		bool m_Msaa4xAllowed;
		uint32 m_MsaaQualityLevel4;
		bool m_Msaa2xAllowed;
		uint32 m_MsaaQualityLevel2;
		// -- DXGI interfaces
		IDXGIDevice* i_DxgiDevice;
		IDXGIAdapter* i_DxgiAdapter;
		IDXGIFactory* i_DxgiFactory;
		IDXGISwapChain* i_DxgiSwapChain;
		// -- Other variables
		SC_HWINDOW h_Window;
		HWND h_WindowWin32;
		uint32 m_Vsync;
		float32 m_BackgroundColor[4];
		uint32 m_WindowSizeX;
		uint32 m_WindowSizeY;
		bool m_IsWindowMinimized;
		bool m_IsWindowMinimizedThisFrameNew;
		bool m_IsWindowMaximizedThisFrameNew;
		bool m_ResizedThisFrame;
		bool Create(SC_HWINDOW ahWindow) override;
		void BeginFrame() override;
		void EndFrame() override;
		void SetVSync(uint32 aVsync) override;
		void SetBackgroundColor(float aBackgroundColor[4]) override;
		bool IsWindowMinimized() override;
		bool IsWindowMinimizedEvent() override;
		bool IsWindowMaximizedEvent() override;
		bool IsWindowResized() override;
		void Dismiss() override;
	};
}
#endif // SC_ALLOW_D3D11