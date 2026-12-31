#pragma once
#include <the-engine/core/engine.h>
#include <the-engine/platform/backend/android/android_platform.h>

namespace TheEngine
{

	class AndroidEngine final : public Engine
	{
	private:


	public:

		AndroidEngine(const EngineConfiguration& engineConfiguration);

		TheEngine::Platform::AndroidPlatform& getAndroidPlatform();

	};

}