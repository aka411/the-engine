#pragma once
#include <the-engine/core/engine.h>
#include <the-engine/platform/backend/desktop/desktop_platform.h>

namespace TheEngine
{

	class DesktopEngine final : public Engine
	{
	private:


	public:

		DesktopEngine(const EngineConfiguration& engineConfiguration);

		TheEngine::Platform::DesktopPlatform& getDesktopPlatform();

	};

}