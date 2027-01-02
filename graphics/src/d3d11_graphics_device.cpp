// In God's Name
#include "d3d11_graphics_device.h"
#ifdef SC_ALLOW_D3D11
#include <core/win32_debug.h>
#include <core/com_helpers.h>

bool scythe::D3D11GraphicsDevice::Create(SC_HWINDOW ahWindow)
{
	// zeroify for Dismiss()
	h_Direct3d11 = NULL;
	i_Device = NULL;
	i_Context = NULL;
	i_DxgiAdapter = NULL;
	i_DxgiDevice = NULL;
	i_DxgiFactory = NULL;
	i_DxgiSwapChain = NULL;
	i_RenderTargetView = NULL;
	// set other defaults
	m_ResizedThisFrame = false;
	m_IsWindowMaximizedThisFrameNew = false;
	m_IsWindowMinimized = false;
	m_IsWindowMinimizedThisFrameNew = false;
	m_Vsync = false;
	m_IsWindowMinimized = false;
	m_BackgroundColor[0] = 0.4;
	m_BackgroundColor[1] = 0.6;
	m_BackgroundColor[2] = 1.0;
	m_BackgroundColor[3] = 1.0;
	// -
	SC_DISMISS_ON_FAILURE(ahWindow.ptr != NULL);
	// loading the Direct3D11 DLL
	h_Direct3d11 = LoadLibraryA("d3d11.dll");
	SC_DISMISS_ON_FAILURE_STANDARD_WIN32(h_Direct3d11 != NULL);
	// getting the D3D11CreateDevice's address
	PFN_D3D11_CREATE_DEVICE h_D3D11CreateDevice = (PFN_D3D11_CREATE_DEVICE)GetProcAddress(h_Direct3d11, "D3D11CreateDevice");
	// creating the device and context
	uint32 m_Flags = 0;
	D3D_FEATURE_LEVEL m_WantedFeatureLevels[3] = {
		D3D_FEATURE_LEVEL_11_0,
		D3D_FEATURE_LEVEL_10_1,
		D3D_FEATURE_LEVEL_10_0,
	};
	// 1: try with the debug layer
	// 2: try without the debug layer but still with hardware acceleration
	// 3: try with warp
	// 4: fail
#ifdef SC_DEBUG
	if (FAILED(h_D3D11CreateDevice(NULL, D3D_DRIVER_TYPE_HARDWARE, NULL, m_Flags | D3D11_CREATE_DEVICE_DEBUG, m_WantedFeatureLevels, 3, D3D11_SDK_VERSION, &i_Device, &m_FeatureLevel, &i_Context)))
	{
		SC_LOG("Debug features unavailable");
#endif // SC_DEBUG
		if (FAILED(h_D3D11CreateDevice(NULL, D3D_DRIVER_TYPE_HARDWARE, NULL, m_Flags, m_WantedFeatureLevels, 3, D3D11_SDK_VERSION, &i_Device, &m_FeatureLevel, &i_Context)))
		{
			SC_LOG("Hardware acceleration disabled");
			SC_DISMISS_ON_FAILURE_HRESULT(h_D3D11CreateDevice(NULL, D3D_DRIVER_TYPE_WARP, NULL, m_Flags, m_WantedFeatureLevels, 3, D3D11_SDK_VERSION, &i_Device, &m_FeatureLevel, &i_Context));
		}
#ifdef SC_DEBUG
	}
#endif // SC_DEBUG
	// check MSAA support
	// 2x
	i_Device->CheckMultisampleQualityLevels(DXGI_FORMAT_R8G8B8A8_UNORM, 2, (UINT*)&m_MsaaQualityLevel2);
	m_Msaa2xAllowed = m_MsaaQualityLevel2 > 0;
	// 4x - in some scenarios 4x is supported but not 2x i think
	i_Device->CheckMultisampleQualityLevels(DXGI_FORMAT_R8G8B8A8_UNORM, 4, (UINT*)&m_MsaaQualityLevel4);
	m_Msaa4xAllowed = m_MsaaQualityLevel4 > 0;
	// 8x
	i_Device->CheckMultisampleQualityLevels(DXGI_FORMAT_R8G8B8A8_UNORM, 8, (UINT*)&m_MsaaQualityLevel8);
	m_Msaa8xAllowed = m_MsaaQualityLevel8 > 0;
	// retrieve the swapchain
	SC_DISMISS_ON_FAILURE_HRESULT(i_Device->QueryInterface(__uuidof(IDXGIDevice), (void**)&i_DxgiDevice));
	SC_DISMISS_ON_FAILURE_HRESULT(i_DxgiDevice->GetParent(__uuidof(IDXGIAdapter), (void**)&i_DxgiAdapter));
	SC_DISMISS_ON_FAILURE_HRESULT(i_DxgiAdapter->GetParent(__uuidof(IDXGIFactory), (void**)&i_DxgiFactory));
	DXGI_SWAP_CHAIN_DESC m_SwapChainDesc;
	memset(&m_SwapChainDesc, 0, sizeof(DXGI_SWAP_CHAIN_DESC));
	m_SwapChainDesc.BufferCount = 1; /* TODO: add flip-model rendering */
	m_SwapChainDesc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	m_SwapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	// m_SwapChainDesc.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_TEARING;
	h_Window = ahWindow;
	h_WindowWin32 = (HWND)sc_window_get_native_handle(h_Window);
	m_SwapChainDesc.OutputWindow = h_WindowWin32;
	m_SwapChainDesc.SampleDesc.Count = 1;
	m_SwapChainDesc.Windowed = TRUE;
	SC_DISMISS_ON_FAILURE_HRESULT(i_DxgiFactory->CreateSwapChain(i_Device, &m_SwapChainDesc, &i_DxgiSwapChain));
	// create an RTV for the swapchain's backbuffer
	ID3D11Texture2D* i_Backbuffer;
	SC_DISMISS_ON_FAILURE_HRESULT(i_DxgiSwapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)&i_Backbuffer));
	SC_DISMISS_ON_FAILURE_HRESULT(i_Device->CreateRenderTargetView(i_Backbuffer, NULL, &i_RenderTargetView));
	i_Backbuffer->Release(); /* this side of the app doesn't need it anymore; release it */
	// get the window size to check if the window was resized
	RECT m_Rect;
	GetClientRect(h_WindowWin32, &m_Rect);
	m_WindowSizeX = m_Rect.right - m_Rect.left;
	m_WindowSizeY = m_Rect.bottom - m_Rect.top;
	return true; /* succeeded */
}

void scythe::D3D11GraphicsDevice::BeginFrame()
{
	// resetting per frame state
	{
		m_ResizedThisFrame = false;
		m_IsWindowMinimizedThisFrameNew = false;
		m_IsWindowMaximizedThisFrameNew = false;
	}
	// window state update checking
	{
		RECT m_Rect;
		GetClientRect(h_WindowWin32, &m_Rect);
		uint32 m_WindowSizeXNew = m_Rect.right - m_Rect.left;
		uint32 m_WindowSizeYNew = m_Rect.bottom - m_Rect.top;
		if (m_WindowSizeX != m_WindowSizeXNew || m_WindowSizeY != m_WindowSizeYNew)
		{
			if (m_WindowSizeXNew == 0 && m_WindowSizeYNew == 0)
			{
				if (!m_IsWindowMinimized)
				{
					m_IsWindowMinimizedThisFrameNew = true;
					SC_LOG("Window minimized");
					m_IsWindowMinimized = true;
				}
			}
			else
			{
				SC_LOG("Window resized from %d w %d h to %d w %d h", m_WindowSizeX, m_WindowSizeY, m_WindowSizeXNew, m_WindowSizeYNew);
				m_WindowSizeX = m_WindowSizeXNew;
				m_WindowSizeY = m_WindowSizeYNew;
				m_ResizedThisFrame = true;
			}
		}
		if (m_IsWindowMinimized)
		{
			if (m_WindowSizeXNew == 0 && m_WindowSizeYNew == 0)
			{

			}
			else
			{
				m_IsWindowMaximizedThisFrameNew = true;
				SC_LOG("Window maximized");
				m_IsWindowMinimized = false;
			}
		}
	}
	// treating resizes
	{
		if (m_ResizedThisFrame)
		{
			i_RenderTargetView->Release(); /* guaranteed to be valid */
			i_DxgiSwapChain->Release(); /* guaranteed to be valid */
			// swapchain creation
			{
				DXGI_SWAP_CHAIN_DESC m_SwapChainDesc;
				memset(&m_SwapChainDesc, 0, sizeof(DXGI_SWAP_CHAIN_DESC));
				m_SwapChainDesc.BufferCount = 1; /* TODO: add flip-model rendering */
				m_SwapChainDesc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
				m_SwapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
				// m_SwapChainDesc.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_TEARING;
				m_SwapChainDesc.OutputWindow = h_WindowWin32;
				m_SwapChainDesc.SampleDesc.Count = 1;
				m_SwapChainDesc.Windowed = TRUE;
				HRESULT h_Result = i_DxgiFactory->CreateSwapChain(i_Device, &m_SwapChainDesc, &i_DxgiSwapChain);
				SC_WIN32_ASSERT6(h_Result);
			}
			// RTV creation
			{
				ID3D11Texture2D* i_Backbuffer;
				HRESULT h_Result = i_DxgiSwapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)&i_Backbuffer);
				SC_WIN32_ASSERT6(h_Result);
				h_Result = i_Device->CreateRenderTargetView(i_Backbuffer, NULL, &i_RenderTargetView);
				SC_WIN32_ASSERT6(h_Result);
				i_Backbuffer->Release(); /* this side of the app doesn't need it anymore; release it */
			}
		}
	}
	// general state setting
	{
		i_Context->ClearRenderTargetView(i_RenderTargetView, m_BackgroundColor);
		i_Context->OMSetRenderTargets(1, &i_RenderTargetView, NULL);
	}
}

void scythe::D3D11GraphicsDevice::EndFrame()
{
	// SC_WIN32_ASSERT6(i_DxgiSwapChain->Present(m_Vsync, DXGI_PRESENT_ALLOW_TEARING));
	HRESULT h_Result = i_DxgiSwapChain->Present(m_Vsync, 0);
	SC_WIN32_ASSERT6(h_Result);
}

void scythe::D3D11GraphicsDevice::SetVSync(uint32 aVsync)
{
	m_Vsync = aVsync;
}

void scythe::D3D11GraphicsDevice::SetBackgroundColor(float aBackgroundColor[4])
{
	memcpy(m_BackgroundColor, aBackgroundColor, 16); /* you can't just = a C array */
}

bool scythe::D3D11GraphicsDevice::IsWindowMinimized()
{
	return m_IsWindowMinimized;
}

bool scythe::D3D11GraphicsDevice::IsWindowMinimizedEvent()
{
	return m_IsWindowMinimizedThisFrameNew;
}

bool scythe::D3D11GraphicsDevice::IsWindowMaximizedEvent()
{
	return m_IsWindowMaximizedThisFrameNew;
}

bool scythe::D3D11GraphicsDevice::IsWindowResized()
{
	return m_ResizedThisFrame;
}

void scythe::D3D11GraphicsDevice::Dismiss()
{
	SC_RELEASE_ON_NON_NULL(i_RenderTargetView);
	SC_RELEASE_ON_NON_NULL(i_DxgiSwapChain);
	SC_RELEASE_ON_NON_NULL(i_DxgiFactory);
	SC_RELEASE_ON_NON_NULL(i_DxgiAdapter);
	SC_RELEASE_ON_NON_NULL(i_DxgiDevice);
	SC_RELEASE_ON_NON_NULL(i_Context);
	SC_RELEASE_ON_NON_NULL(i_Device);
	if (h_Direct3d11)
	{
		FreeLibrary(h_Direct3d11);
	}
	delete this;
}
#endif // SC_ALLOW_D3D11