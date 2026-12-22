// BismIllahIRRahmaanIRRaheem
#pragma once
#include <graphics/coredef.h>

namespace scythe
{
	struct IGraphicsDevice
	{
		// false on failure
		virtual bool Create() = 0;
		virtual void BeginFrame() = 0;
		virtual void EndFrame() = 0;
		// handles memory freeing of the class' internal data
		virtual void Dismiss() = 0;
	};
}