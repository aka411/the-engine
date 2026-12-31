#include<the-engine/core/engine-interface/desktop_engine.h>

namespace TheEngine
{


	DesktopEngine::DesktopEngine(const EngineConfiguration& engineConfiguration):
		Engine(engineConfiguration)
	{

	}

	TheEngine::Platform::DesktopPlatform& DesktopEngine::getDesktopPlatform()
	{
		return static_cast<TheEngine::Platform::DesktopPlatform&>(*m_platform);
	}

}