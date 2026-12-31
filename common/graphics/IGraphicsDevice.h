// BismIllahIRRahmaanIRRaheem
#pragma once
#include <graphics/coredef.h>
#include <core/window.h>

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
		// handles memory freeing of the class' internal data
		virtual void Dismiss() = 0;
	};
	// Input: 
	// ahWindow (H andle) -> window for the device to be initialized for (can be NULL only in specified backends)
	// Output:
	// oiGraphicsDevice (O utput reference to an I nterface) -> output graphics device (NULL only on failure)
	void CreateGraphicsDevice(IGraphicsDevice*& oiGraphicsDevice, SC_HWINDOW ahWindow);
}