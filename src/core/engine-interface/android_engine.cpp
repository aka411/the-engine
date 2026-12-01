#include<the-engine/core/engine-interface/android_engine.h>


namespace TheEngine
{

	AndroidEngine::AndroidEngine(const EngineConfiguration& engineConfiguration) :
		Engine(engineConfiguration)
	{

	}


	TheEngine::Platform::AndroidPlatform& AndroidEngine::getAndroidPlatform()
	{
		return static_cast<TheEngine::Platform::AndroidPlatform&>(*m_platform);
	}



}