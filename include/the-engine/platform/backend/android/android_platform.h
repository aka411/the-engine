#pragma once
#include <the-engine/platform/i_platform.h>
#include <the-engine/platform/backend/android/android_file_system.h>
#include <the-engine/platform/backend/android/android_input_system.h>
#include <the-engine/platform/backend/android/android_vulkan_window.h>

namespace TheEngine
{
	class EngineLifeCycleHandler;
}


namespace TheEngine::Platform
{

	class AndroidPlatform final : public IPlatform
	{
	private:

		std::vector<EngineEvent> m_inputQueue;
		bool m_keyStates[512]{ false };

		AndroidFileSystem m_androidFileSystem;
		AndroidInputSystem m_androidInputSystem;
		AndroidVulkanWindow m_androidVulkanWindow;

	public:

		AndroidPlatform(EngineLifeCycleHandler& engineLifeCycleHandler);
		virtual ~AndroidPlatform() override;

		// FileSystem System
		virtual File open(const Path& path) override;
		virtual size_t getFileSize(const Path& path) override;


		//Input System
		virtual bool isKeyPressed(int keycode) override;
		virtual bool pollEvent(EngineEvent& outEvent) override;


		//Window System
		virtual WindowExtent getWindowExtent() const override;
		virtual RenderingSystem::IRenderDevice& getRenderDevice() override;


		void setAndroidApp(android_app& androidApp);
		void passInAndroidInputBuffer(android_input_buffer* inputBuffer);
		void handleCmd(const int32_t cmd);
	};



}