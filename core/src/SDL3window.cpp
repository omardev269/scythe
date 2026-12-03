// BismIllahIRRahmaanIRRaheem
/* SDL3 window class implementation */

#include <core/window.h>
#include <SDL3/SDL.h>
#include <core/corertdebug.h>
#include <core/threading.h>

struct InternalWindowPackage {
	SC_MUTEX h_Mutex; /* locked by every write to the package, never by reads */
#ifdef SC_WINDOWS
	void* p_NativeWindowsWindow;
#endif // SC_WINDOWS
	SDL_Window* p_SdlWindow;
	bool m_ShouldClose;
	bool m_SizeChanged;
};

bool scythe::Window::Create(const char* aTitle, uint32 aWidth, uint32 aHeight)
{
	
	p_Package = sc_alloc(sizeof(InternalWindowPackage));
	
	InternalWindowPackage* p_Iwp = ((InternalWindowPackage*)p_Package);
	SC_MUTEX_CREATE(&p_Iwp->h_Mutex);
	SC_WRITE_LOCK(p_Iwp->h_Mutex);
	p_Iwp->m_ShouldClose = false;
	p_Iwp->m_SizeChanged = false;
	p_Iwp->p_SdlWindow = SDL_CreateWindow(aTitle, aWidth, aHeight, SDL_WINDOW_RESIZABLE);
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
	{
		SC_WRITE_LOCK(p_Iwp->h_Mutex);
		p_Iwp->m_ShouldClose = false;
		p_Iwp->m_SizeChanged = false;
	}
	SDL_Event m_Event;
	while (SDL_PollEvent(&m_Event)) {
		if (m_Event.type == SDL_EVENT_QUIT) {
			SC_WRITE_LOCK(p_Iwp->h_Mutex);
			p_Iwp->m_ShouldClose = true;
		}
		else if (m_Event.type == SDL_EVENT_WINDOW_RESIZED) {
			int32 m_Width;
			int32 m_Height;
			SDL_GetWindowSizeInPixels(p_Iwp->p_SdlWindow, &m_Width, &m_Height);
			if (m_Width != 0 && m_Height != 0) { /* sometimes (0,0) means minimized, so in this case the size technically didn't change */
				SC_WRITE_LOCK(p_Iwp->h_Mutex);
				p_Iwp->m_SizeChanged = true;
			}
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

bool scythe::Window::HasSizeChanged()
{
	InternalWindowPackage* p_Iwp = ((InternalWindowPackage*)p_Package);
	return p_Iwp->m_SizeChanged;
}

void* scythe::Window::GetNativeWindow()
{
	InternalWindowPackage* p_Iwp = ((InternalWindowPackage*)p_Package);
	return p_Iwp->p_NativeWindowsWindow;
}

void scythe::Window::Dismiss()
{
	InternalWindowPackage* p_Iwp = ((InternalWindowPackage*)p_Package);
	if (p_Iwp) {
		{
			SC_WRITE_LOCK(p_Iwp->h_Mutex);
			if (p_Iwp->p_SdlWindow) {
				SDL_DestroyWindow(p_Iwp->p_SdlWindow);
				p_Iwp->p_SdlWindow = NULL;
			}
		}
		SC_MUTEX_DESTROY(&p_Iwp->h_Mutex);
		sc_free(p_Iwp);
		p_Package = NULL;
	}
	sc_free(this);
}
