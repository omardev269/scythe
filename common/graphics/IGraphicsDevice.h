// BismIllahIRRahmaanIRRaheem
#pragma once
#include <graphics/coredef.h>
#include <core/window.h>

/*
* RESPONSIBILITIES OF THE IGraphicsDevice STRUCT AND ALL OF ITS IMPLEMENTATIONS
* To serve as the parent of ALL interfaces in the Graphics section of this engine (passed as a param on creation)
* To gracefully return false after any important issue during creation
* (FOR THE FACTORY void CreateGraphicsDevice(IGraphicsDevice*&, SC_HWINDOW)) To choose the newest and most platform specific backend first but gracefully go to the less preferred (preferability was just noted behind) on an issue if there is another backend
* (NOT CURRENTLY - BUT PLANNED) To be a thread safe struct that is only limited by its backend in its concurrency
* To serve as the system that detects changes in the window directly related to most rendering operations (ie.. window resize / minimize)
* To serve data directly related to the window being used
* To serve data directly related to the physical graphics device being used and modify its state when requested
* IMPORTANT NOTE: All child interfaces from IGraphicsDevice MUST not be classes - rather struct interfaces to facilitate getting necessary information
* ANOTHER IMPORTANT NOTE FOR ALL IGraphicsDevice CHILDREN: Any platform presumption must be after a presumption comment inserted by the writer of the presumption (// PRESUMPTION: [your presumption])
*/

namespace scythe
{
	struct IGraphicsDevice
	{
		// false on failure
		virtual bool Create(SC_HWINDOW ahWindow) = 0;
		virtual void BeginFrame() = 0;
		virtual void EndFrame() = 0;
		virtual void SetVSync(uint32 aVsync) = 0;
		virtual void SetBackgroundColor(float aBackgroundColor[4]) = 0;
		virtual bool IsWindowMinimized() = 0;
		// NOTE: Reset per frame to false
		virtual bool IsWindowMinimizedEvent() = 0;
		// NOTE: Reset per frame to false
		virtual bool IsWindowMaximizedEvent() = 0;
		// NOTE: Does not return true if the window is maximized or minimized, reset per frame to false
		virtual bool IsWindowResized() = 0;
		// handles memory freeing of the class' internal data (via delete this; preferably)
		virtual void Dismiss() = 0;
	};
	// Input: 
	// ahWindow (H andle) -> window for the device to be initialized for (can be NULL only in specified backends)
	// Output:
	// oiGraphicsDevice (O utput reference to an I nterface) -> output graphics device (NULL only on failure)
	void CreateGraphicsDevice(IGraphicsDevice*& oiGraphicsDevice, SC_HWINDOW ahWindow);
}