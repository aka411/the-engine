#include <the-engine/core/engine.h>
#include <the-engine/core/application.h>
#include <the-engine/platform/i_platform.h>



#ifdef PLATFORM_PC

#include <the-engine/platform/backend/desktop/desktop_platform.h>

#elif PLATFORM_ANDROID

#include <the-engine/platform/backend/android/android_platform.h>

#elif PLATFORM_TEST
//Do nothing
#else
#error("No Platform")
#endif


namespace TheEngine
{

	void Engine::onWindowCreate(const WindowExtent& windowExtent)
	{
		m_renderingSystem.onWindowCreate(windowExtent);
	}

	void Engine::onWindowResize(const WindowExtent& windowExtent)
	{
		m_renderingSystem.onWindowResize(windowExtent);
	}

	void Engine::onWindowDestroy()
	{
		m_renderingSystem.onWindowDestroy();
	}


	std::unique_ptr<TheEngine::Platform::IPlatform> Engine::createPlatform(const EngineConfiguration& engineConfiguration)
	{

		std::unique_ptr<TheEngine::Platform::IPlatform> platform;
#ifdef PLATFORM_PC


		platform = std::make_unique<TheEngine::Platform::DesktopPlatform>(engineConfiguration, *this);


#elif PLATFORM_ANDROID

		platform = std::make_unique<TheEngine::Platform::AndroidPlatform>(*this);

#elif PLATFORM_TEST
		//Do nothing
#else
#error("No Platform")
#endif

		return std::move(platform);//can this be NROV ed?
	}


	Engine::Engine(const EngineConfiguration& engineConfiguration) :
		m_platform(std::move(createPlatform(engineConfiguration))),
		m_renderingSystem(m_platform->getRenderDevice(), *m_platform),
		m_audioSystem(*m_platform)
	{


		m_isEngineRunning = true;
	}

	void Engine::run(Application& app)
	{
		EngineEvent event{};

		while (m_platform->pollEvent(event))
		{
			app.onEvent(event);
		}
	}

	TheEngine::Platform::IPlatform& Engine::getPlatform()
	{
		return *m_platform;
	}

	TheEngine::RenderingSystem::RenderingSystem& Engine::getRenderingSystem()
	{
		return m_renderingSystem;
	}

	TheEngine::AudioSystem::AudioSystem& Engine::getAudioSystem()
	{
		return m_audioSystem;
	}

	bool Engine::isEngineRunning() const
	{
		return m_isEngineRunning;
	}
}