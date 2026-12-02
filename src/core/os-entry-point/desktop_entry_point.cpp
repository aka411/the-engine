
#ifdef PLATFORM_PC

#include <the-engine/core/engine-interface/desktop_engine.h>
#include <the-engine/core/application.h>
#include <the-engine/utils/stop_watch.h>

#include <cassert>

int main(int argc, char** argv)
{

	TheEngine::Application* app = TheEngine::createApplication();

	assert(app != nullptr);

	TheEngine::EngineConfiguration engineConfiguration = app->getEngineConfiguration();
	TheEngine::DesktopEngine engine(engineConfiguration);

	engine.getDesktopPlatform().onWindowCreate(engine.getDesktopPlatform().getWindowExtent());
	
	app->onInit(engine);

	TheEngine::StopWatch stopWatch{};

	stopWatch.start();

	while (engine.isEngineRunning())
	{
		engine.run(*app);
		app->onUpdate(stopWatch.setOriginNowAndGetDeltaTimeInMs());
	}
	stopWatch.stop();

	delete app;
	return 0;
}

#endif