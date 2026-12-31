#pragma once
#include <the-engine/platform/i_platform.h>
#include <optional>
#include <the-engine/rendering-system/api-backend/vulkan/vulkan_render_device.h>

#include <the-engine/platform/backend/i_vulkan_surface_creator.h>

namespace TheEngine
{
	class EngineConfiguration;
	class EngineLifeCycleHandler;
}

class SDL_Window;
namespace TheEngine::Platform
{

	class DesktopPlatform final : public IPlatform , public IVulkanSurfaceCreator
	{
	private:

		EngineLifeCycleHandler& m_engineLifeCycleHandler;


		std::vector<EngineEvent> m_inputQueue;
		bool m_keyStates[512]{ false };



		SDL_Window* m_sdlWindow{ nullptr };

		std::unique_ptr<IFileSystem> m_fileSystem;

		std::optional<TheEngine::RenderingSystem::VulkanBackend::VulkanRenderDevice> m_vulkanRenderDevice;

		void initiateRenderDevice(const EngineConfiguration& engineConfiguration);

	public:

		DesktopPlatform(const EngineConfiguration& engineConfiguration, EngineLifeCycleHandler& engineLifeCycleHandler);
		virtual ~DesktopPlatform() override;

		// FileSystem System
		virtual File open(const Path& path) override;
		virtual size_t getFileSize(const Path& path) override;


		//Input System
		virtual bool isKeyPressed(int keycode) override;
		virtual bool pollEvent(EngineEvent& outEvent) override;


		//Window System
		virtual WindowExtent getWindowExtent() const override;
		virtual RenderingSystem::IRenderDevice& getRenderDevice() override;
		VkSurfaceKHR createVkSurfaceKHR(VkInstance vkInstance) override;

		void onWindowCreate(const WindowExtent& windowExtent);
	};



}