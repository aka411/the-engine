#pragma once

namespace TheEngine
{
	struct WindowExtent;
}


namespace TheEngine
{


	class EngineLifeCycleHandler 
	{
	private:

	public :


		virtual void onWindowCreate(const WindowExtent& windowExtent) = 0;
		virtual void onWindowResize(const WindowExtent& windowExtent) = 0;
		virtual void onWindowDestroy() = 0;

	};



}