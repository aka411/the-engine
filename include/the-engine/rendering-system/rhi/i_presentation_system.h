#pragma once
#include <the-engine/core/engine_core_data_types.h>


namespace TheEngine::RenderingSystem
{
	class ICommandBuffer;

	class IPresentationSystem
	{
	
	
	private:



	public:

		IPresentationSystem() = default;

		virtual ~IPresentationSystem() = default;
	
		virtual void startFrame() = 0 ;

		virtual const int getCurrentFrameIndex() const = 0;
		virtual const int getTotalNumberOfFrames() const = 0;

		virtual ICommandBuffer& getRenderCommandBuffer() = 0;
		//Implcity know which frame its from 
		virtual void submitRenderCommandBuffer(ICommandBuffer& commandBuffer) = 0;

		virtual void endFrame() = 0;

		//

		virtual void onWindowCreate(const WindowExtent& windowExtent) = 0;
		virtual void onWindowResize(const WindowExtent& windowExtent) = 0;
		virtual void onWindowDestroy() = 0;
	};


}