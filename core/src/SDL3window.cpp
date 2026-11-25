// BismIllahIRRahmaanIRRaheem
/* SDL3 window class implementation */

#include <core/window.h>
#include <SDL3/SDL.h>
#include <core/corertdebug.h>

struct InternalWindowPackage {
#ifdef SC_WINDOWS
	void* p_NativeWindowsWindow;
#endif // SC_WINDOWS
	SDL_Window* p_SdlWindow;
	bool m_ShouldClose;
};

bool scythe::Window::Create(const char* aTitle, uint32 aWidth, uint32 aHeight)
{
	p_Package = sc_alloc(sizeof(InternalWindowPackage));
	InternalWindowPackage* p_Iwp = ((InternalWindowPackage*)p_Package);
	p_Iwp->m_ShouldClose = false;
	p_Iwp->p_SdlWindow = SDL_CreateWindow(aTitle, aWidth, aHeight, 0);
	if (!p_Iwp->p_SdlWindow) {
		SC_LOG("Window creation failed");
		SC_LOG(SDL_GetError());
		return false;
	}
#ifdef SC_WINDOWS
	p_Iwp->p_NativeWindowsWindow = SDL_GetPointerProperty(SDL_GetWindowProperties(p_Iwp->p_SdlWindow), SDL_PROP_WINDOW_WIN32_HWND_POINTER, NULL);
#else
	p_Iwp->p_NativeWindowsWindow = NULL;
#endif // SC_WINDOWS
	return true;
}

void scythe::Window::BeginFrame()
{
	InternalWindowPackage* p_Iwp = ((InternalWindowPackage*)p_Package);
	p_Iwp->m_ShouldClose = false;
	SDL_Event m_Event;
	while (SDL_PollEvent(&m_Event)) {
		if (m_Event.type == SDL_EVENT_QUIT) {
			p_Iwp->m_ShouldClose = true;
		}
	}
}

void scythe::Window::EndFrame()
{

}

bool scythe::Window::ShouldClose()
{
	InternalWindowPackage* p_Iwp = ((InternalWindowPackage*)p_Package);
	return p_Iwp->m_ShouldClose;
}

void* scythe::Window::GetNativeWindow()
{
	InternalWindowPackage* p_Iwp = ((InternalWindowPackage*)p_Package);
	return p_Iwp->p_NativeWindowsWindow;
}

void scythe::Window::Dismiss()
{
	SDL_DestroyWindow(((InternalWindowPackage*)p_Package)->p_SdlWindow);
	InternalWindowPackage* p_Iwp = ((InternalWindowPackage*)p_Package);
	p_Iwp->m_ShouldClose = true;
	sc_free(this);
}
