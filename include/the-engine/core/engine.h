#pragma once
#include <the-engine/rendering-system/rendering_system.h>
#include <the-engine/audio-system/audio_system.h>
#include <the-engine/core/engine-interface/engine_lifecycle_handler.h>
#include <the-engine/platform/i_platform.h>
#include <memory>


namespace TheEngine
{

	class Application;
	class Engine : public EngineLifeCycleHandler
	{

	protected:



		std::unique_ptr<TheEngine::Platform::IPlatform> m_platform;
		TheEngine::RenderingSystem::RenderingSystem m_renderingSystem;
		TheEngine::AudioSystem::AudioSystem m_audioSystem;


		bool m_isEngineRunning{ false };

		enum class EngineState
		{
			ALL_SYSTEMS_ACTIVE,
			READY_TO_CLOSE,
			PAUSED,
			RUNNING_WITH_ALL_SYSTEMS_ACTIVE,
			RUNNING_WAITING_FOR_ALL_SYSTEMS_TO_ACTIVATE
		};



		void onWindowCreate(const WindowExtent& windowExtent)  final;
		void onWindowResize(const WindowExtent& windowExtent)  final;
		void onWindowDestroy() final;


		std::unique_ptr<TheEngine::Platform::IPlatform> createPlatform(const EngineConfiguration& engineConfiguration);

	public:

		Engine(const EngineConfiguration& engineConfiguration);
		virtual ~Engine() = default;



		void run(Application& app);


		TheEngine::Platform::IPlatform& getPlatform();
		TheEngine::RenderingSystem::RenderingSystem& getRenderingSystem();
		TheEngine::AudioSystem::AudioSystem& getAudioSystem();

		bool isEngineRunning() const;


	};



}