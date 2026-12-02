#pragma once
#include <the-engine/rendering-system/api-backend/vulkan/vulkan_render_device.h>
#include <the-engine/platform/backend/i_vulkan_surface_creator.h>
#include <string_view>
#include <optional>

struct android_app;

namespace TheEngine
{
	class EngineLifeCycleHandler;
}


namespace TheEngine::Platform
{

	class AndroidVulkanWindow final : public IVulkanSurfaceCreator
	{
	private:

		android_app* m_androidApp{ nullptr };


		std::optional<RenderingSystem::VulkanBackend::VulkanRenderDevice> m_vulkanRenderDevice;


		EngineLifeCycleHandler& m_engineLifeCycleHandler;
		
		void onWindowCreate();

	public:

		AndroidVulkanWindow(EngineLifeCycleHandler& engineLifeCycleHandler);

		WindowExtent getWindowExtent() const ;
		RenderingSystem::IRenderDevice& getRenderDevice();

		VkSurfaceKHR createVkSurfaceKHR(VkInstance vkInstance) override;

		//Android Specific Methods
		void handleCmd(const int32_t cmd);
		void setAndroidApp(android_app& androidApp);

	};

}