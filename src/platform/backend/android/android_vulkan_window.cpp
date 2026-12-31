#include <the-engine/platform/backend/android/android_vulkan_window.h>

#include <volk.h>
#include <VkBootstrap.h>

#include <the-engine/rendering-system/api-backend/vulkan/vulkan_render_device.h>

#include <game-activity/native_app_glue/android_native_app_glue.h>
#include <the-engine/core/engine-interface/engine_lifecycle_handler.h>

namespace TheEngine::Platform
{




	AndroidVulkanWindow::AndroidVulkanWindow(EngineLifeCycleHandler& engineLifeCycleHandler) :
		m_engineLifeCycleHandler(engineLifeCycleHandler)
	{



		std::vector<const char*> required_instance_extensions{ VK_KHR_SURFACE_EXTENSION_NAME };
		required_instance_extensions.push_back(VK_KHR_ANDROID_SURFACE_EXTENSION_NAME);


		volkInitialize();
		uint32_t extensionCount{ 2 };
		vkb::InstanceBuilder builder;
		builder.set_app_name("Vulkan Renderer")
			.request_validation_layers(true)
			.require_api_version(1, 3, 0)
			//.use_default_debug_messenger(false)
			.enable_extensions(extensionCount, required_instance_extensions.data());

		auto instRet = builder.build();

		if (!instRet)
		{
			//std::cout << "Failed to create Vulkan instance: " << instRet.error().message() << std::endl;
			assert(false && "Failed to create Vulkan instance");
		}

		vkb::Instance vkbInstance = instRet.value();


		volkLoadInstanceOnly(vkbInstance.instance);


		m_vulkanRenderDevice.emplace(*this, vkbInstance);
	}

	WindowExtent AndroidVulkanWindow::getWindowExtent() const
	{

		WindowExtent windowExtent{};
		auto& logical = windowExtent.logical;
		auto& framebuffer = windowExtent.framebuffer;

		int logicalWidth{ 0 };
		int logicalHeight{ 0 };

		int framebufferWidth{ 0 };
		int framebufferHeight{ 0 };

		assert(m_androidApp != nullptr && "m_androidApp is nullptr");
		auto* androidNativeWindow = m_androidApp->window;
		assert(androidNativeWindow != nullptr && " androidNativeWindow is nullptr");

		logical.width = AConfiguration_getScreenWidthDp(m_androidApp->config);
		logical.height = AConfiguration_getScreenHeightDp(m_androidApp->config);
		framebuffer.width = ANativeWindow_getWidth(androidNativeWindow);
		framebuffer.height = ANativeWindow_getHeight(androidNativeWindow);

		return windowExtent;
	}

	RenderingSystem::IRenderDevice& AndroidVulkanWindow::getRenderDevice()
	{
		assert(m_vulkanRenderDevice.has_value() && " ");
		return *m_vulkanRenderDevice;
	}

	VkSurfaceKHR AndroidVulkanWindow::createVkSurfaceKHR(VkInstance vkInstance)
	{
			assert(m_androidApp != nullptr && "VulkanWindow : m_androidApp is nullptr");
			assert(m_androidApp->window != nullptr && "ANativeWindow is nullptr");


			VkSurfaceKHR vkSurfaceKHR{};

			VkAndroidSurfaceCreateInfoKHR vkAndroidSurfaceCreateInfoKHR{};
			vkAndroidSurfaceCreateInfoKHR.sType = VK_STRUCTURE_TYPE_ANDROID_SURFACE_CREATE_INFO_KHR;
			vkAndroidSurfaceCreateInfoKHR.flags = 0;
			vkAndroidSurfaceCreateInfoKHR.window = m_androidApp->window;
			vkAndroidSurfaceCreateInfoKHR.pNext = nullptr;


			const auto surfaceCreationResult = vkCreateAndroidSurfaceKHR(vkInstance, &vkAndroidSurfaceCreateInfoKHR, nullptr, &vkSurfaceKHR);

			if (surfaceCreationResult != VK_SUCCESS)
			{
				assert(false && "Failed to create android surface");
			}

			return vkSurfaceKHR;
		
	}

	void AndroidVulkanWindow::handleCmd(const int32_t cmd)
	{

		switch (cmd)
		{
		case APP_CMD_INIT_WINDOW:
		{
			m_vulkanRenderDevice->setRecreateVkSurfaceKHR(true);
			m_engineLifeCycleHandler.onWindowCreate(getWindowExtent());

		}
		break;

		case APP_CMD_WINDOW_RESIZED:
		{
			m_vulkanRenderDevice->setRecreateVkSurfaceKHR(false);
			m_engineLifeCycleHandler.onWindowResize(getWindowExtent());
		}
		break;


		case APP_CMD_TERM_WINDOW:
		{
			m_engineLifeCycleHandler.onWindowDestroy();
		}
		break;
		case APP_CMD_DESTROY:
		{
			//m_engineLifeCycleHandler.onProcessClose();
		}
			break;
		default:
			break;
		}
	}

	void AndroidVulkanWindow::setAndroidApp(android_app& androidApp)
	{
		m_androidApp = &androidApp;
	}

}