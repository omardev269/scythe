// BismIllahIRRahmaanIRRaheem

#include <core/window.h>
#ifdef SC_WIN32
#include <core/memory.h>
#include <core/Windows.h>
#include <core/stdio.h>
#include <core/debug.h>
#include <core/win32_debug.h>

struct Window {
	HWND h_Window;
	uint32 m_Width;
	uint32 m_Height;
	ATOM m_ClassAtom;
	bool m_ShouldClose;
	bool m_Resizable;
	bool m_Borderless;
};

static volatile uint64 g_NumberClassesByThisFile = 0;

static LRESULT CALLBACK sc_window_proc(
	_In_ HWND hWnd,
	_In_ UINT Msg,
	_In_ WPARAM wParam,
	_In_ LPARAM lParam)
{
	if (Msg == WM_NCCREATE)
	{
		CREATESTRUCTA* p_Create = (CREATESTRUCTA*)lParam;
		struct Window* p_NewWindow = (struct Window*)p_Create->lpCreateParams;
		p_NewWindow->h_Window = hWnd;
		SetWindowLongPtrA(hWnd, GWLP_USERDATA, (LONG_PTR)p_NewWindow);
		return DefWindowProcA(hWnd, Msg, wParam, lParam);
	}

	struct Window* p_Window = (struct Window*)GetWindowLongPtrA(hWnd, GWLP_USERDATA);
	if (p_Window == NULL)
	{
		return DefWindowProcA(hWnd, Msg, wParam, lParam);
	}

	switch (Msg)
	{
	case WM_CLOSE:
		p_Window->m_ShouldClose = true;
		return 0;
	case WM_SIZE:
		p_Window->m_Width = (uint32)LOWORD(lParam);
		p_Window->m_Height = (uint32)HIWORD(lParam);
		return 0;
	case WM_DESTROY:
		p_Window->m_ShouldClose = true;
		return 0;
	}

	return DefWindowProcA(hWnd, Msg, wParam, lParam);
}

SC_HWINDOW sc_window_create(struct SC_WINDOW_DESC* apWindowDesc)
{
	SC_HWINDOW h_Window;
	h_Window.ptr = NULL;

	HINSTANCE h_Instance = GetModuleHandleA(NULL);

	struct Window* p_Window = (struct Window*)sc_alloc(sizeof(struct Window));
	if (p_Window == NULL)
	{
		return h_Window;
	}
	ZeroMemory(p_Window, sizeof(struct Window));
	p_Window->m_Width = apWindowDesc->Width;
	p_Window->m_Height = apWindowDesc->Height;
	p_Window->m_Resizable = apWindowDesc->Resizable;
	p_Window->m_Borderless = apWindowDesc->Borderless;
	// window class
	ATOM m_ClassAtom;
	{
		WNDCLASSA m_WindowClass;
		ZeroMemory(&m_WindowClass, sizeof(WNDCLASSA));
		m_WindowClass.style = CS_VREDRAW | CS_HREDRAW | CS_OWNDC;
		// class name
		{
			char m_ClassName[256]; /* https://learn.microsoft.com/en-us/windows/win32/api/winuser/ns-winuser-wndclassa: The maximum length for lpszClassName is 256. If lpszClassName is greater than the maximum length, the RegisterClass function will fail */
			snprintf(m_ClassName, sizeof(m_ClassName), "scythe_win32_class_%lld", InterlockedIncrement64(&g_NumberClassesByThisFile));
			m_WindowClass.lpszClassName = m_ClassName;
		}
		m_WindowClass.hCursor = LoadCursorA(NULL, (LPCSTR)IDC_ARROW);
		m_WindowClass.lpfnWndProc = sc_window_proc;
		m_WindowClass.hInstance = h_Instance;
		m_ClassAtom = RegisterClassA(&m_WindowClass);
	}
	DWORD m_Error = GetLastError();
	SC_WIN32_ASSERT0(m_ClassAtom != 0);
	DWORD m_Style = WS_POPUP;
	if (!p_Window->m_Borderless)
	{
		m_Style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
		if (p_Window->m_Resizable)
		{
			m_Style |= WS_THICKFRAME | WS_MAXIMIZEBOX;
		}
	}
	RECT m_Rect = { 0, 0, (LONG)p_Window->m_Width, (LONG)p_Window->m_Height };
	AdjustWindowRect(&m_Rect, m_Style, FALSE);
	HWND h_Created = CreateWindowA(MAKEINTRESOURCEA(m_ClassAtom), apWindowDesc->Title, m_Style, CW_USEDEFAULT, CW_USEDEFAULT, m_Rect.right - m_Rect.left, m_Rect.bottom - m_Rect.top, NULL, NULL, h_Instance, p_Window);
	SC_WIN32_ASSERT0(h_Created != NULL);
	p_Window->h_Window = h_Created;
	p_Window->m_ClassAtom = m_ClassAtom;
	ShowWindow(h_Created, SW_SHOW);
	h_Window.ptr = (void*)p_Window;
	return h_Window;
}

void sc_window_begin_frame(SC_HWINDOW ahWindow)
{
	struct Window* p_Window = (struct Window*)ahWindow.ptr;
	SC_ASSERT0(p_Window != NULL);
	MSG m_Message;
	while (PeekMessageA(&m_Message, p_Window->h_Window, 0, 0, PM_REMOVE))
	{
		if (m_Message.message == WM_QUIT)
		{
			p_Window->m_ShouldClose = true;
			continue;
		}
		TranslateMessage(&m_Message);
		DispatchMessageA(&m_Message);
	}
}

bool sc_window_should_close(SC_HWINDOW ahWindow)
{
	struct Window* p_Window = (struct Window*)ahWindow.ptr;
	SC_ASSERT0(p_Window != NULL);
	return p_Window->m_ShouldClose;
}

void* sc_window_get_native_handle(SC_HWINDOW ahWindow)
{
	struct Window* p_Window = (struct Window*)ahWindow.ptr;
	SC_ASSERT0(p_Window != NULL);
	return (void*)p_Window->h_Window;
}

// the backend in this case IS the operating system so it is the same as the "native" handle getter
void* sc_window_get_backend_handle(SC_HWINDOW ahWindow)
{
	struct Window* p_Window = (struct Window*)ahWindow.ptr;
	SC_ASSERT0(p_Window != NULL);
	return (void*)p_Window->h_Window;
}

void* sc_get_native_system_handle(SC_HWINDOW ahWindow)
{
	struct Window* p_Window = (struct Window*)ahWindow.ptr;
	SC_ASSERT0(p_Window != NULL);
	return (void*)p_Window->h_Window;
}

void* sc_get_native_handle(SC_HWINDOW ahWindow)
{
	struct Window* p_Window = (struct Window*)ahWindow.ptr;
	SC_ASSERT0(p_Window != NULL);
	return (void*)p_Window->h_Window;
}

void sc_window_destroy(SC_HWINDOW ahWindow)
{
	struct Window* p_Window = (struct Window*)ahWindow.ptr;
	SC_ASSERT0(p_Window != NULL);
	if (p_Window->h_Window != NULL)
	{
		DestroyWindow(p_Window->h_Window);
	}
	UnregisterClassA(MAKEINTRESOURCEA(p_Window->m_ClassAtom), GetModuleHandleA(NULL));
	sc_free(p_Window);
}
#endif // SC_WIN32