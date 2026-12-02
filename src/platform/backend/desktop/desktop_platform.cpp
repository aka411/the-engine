#include<the-engine/platform/backend/desktop/desktop_platform.h>
#include <cassert>
#include <SDL3/SDL_video.h>
#include <SDL3/SDL_events.h>
#include <VkBootstrap.h>
#include <volk.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_vulkan.h>
#include <the-engine/rendering-system/api-backend/vulkan/vulkan_render_device.h>
#include <iostream>
#include <the-engine/core/engine-interface/engine_lifecycle_handler.h>

#ifdef PLATFORM_PC
#include <engine_build_config.h>
#if defined(__linux__)

#include <the-engine/platform/backend/desktop/linux_file_system.h>

#elif(WIN32)

#include <the-engine/platform/backend/desktop/windows_file_system.h>

#endif
#endif

namespace TheEngine::Platform
{
	void DesktopPlatform::initiateRenderDevice(const EngineConfiguration& engineConfiguration)
	{
		SDL_Init(SDL_INIT_VIDEO);
		m_sdlWindow = SDL_CreateWindow(
			"TheEngine(Vulkan 1.3)",
			engineConfiguration.logicalWindowExtend.width, engineConfiguration.logicalWindowExtend.height,
			SDL_WINDOW_RESIZABLE | SDL_WINDOW_VULKAN | SDL_WINDOW_HIGH_PIXEL_DENSITY
		);


		uint32_t extensionCount{ 0 };
		const char* const* extensions = SDL_Vulkan_GetInstanceExtensions(&extensionCount);
	

		volkInitialize();

		vkb::InstanceBuilder builder;
		builder.set_app_name("Vulkan Renderer")
			.request_validation_layers(true)
			.require_api_version(1, 3, 0)
			.use_default_debug_messenger()
			.enable_extensions(extensionCount, extensions);

		auto instRet = builder.build();

	

		if (!instRet)
		{
			std::cout << "Failed to create Vulkan instance: " << instRet.error().message() << std::endl;
			assert(false && "Failed to create Vulkan instance");
		}

		vkb::Instance vkbInstance = instRet.value();


		volkLoadInstanceOnly(vkbInstance.instance);

		auto vkSurfaceKHR = createVkSurfaceKHR(vkbInstance.instance);


		m_vulkanRenderDevice.emplace(*this, vkbInstance, vkSurfaceKHR);
	}


	DesktopPlatform::DesktopPlatform(const EngineConfiguration& engineConfiguration, EngineLifeCycleHandler& engineLifeCycleHandler):
		m_engineLifeCycleHandler(engineLifeCycleHandler)
	{

#ifdef PLATFORM_PC
#if defined(__linux__)

		m_fileSystem = std::make_unique<LinuxFileSystem>(THE_ENGINE_BASE_ASSET_PATH);

#elif(WIN32)

		m_fileSystem = std::make_unique<WindowsFileSystem>(THE_ENGINE_BASE_ASSET_PATH);

#endif
#elif PLATFORM_ANDROID

		//Do nothing

#elif PLATFORM_TEST
		//Do nothing
#else
#error("No Platform")
#endif


		initiateRenderDevice(engineConfiguration);


	}

	DesktopPlatform::~DesktopPlatform()
	{

	}

	// FileSystem System
	File DesktopPlatform::open(const Path& path)
	{
		return m_fileSystem->open(path);
	}

	size_t DesktopPlatform::getFileSize(const Path& path)
	{
		return m_fileSystem->getFileSize(path);
	}



	bool DesktopPlatform::isKeyPressed(int keycode)
	{
		assert(false && "TODO");
		return false;
	}

	bool DesktopPlatform::pollEvent(EngineEvent& outEvent)
	{

		SDL_Event sdlEvent;

		if (SDL_PollEvent(&sdlEvent))
		{
			// Translation logic happens here
			switch (sdlEvent.type)
			{
				//SDL_EVENT_WINDOW_FIRST


			case SDL_EVENT_WINDOW_RESIZED:
			{

				outEvent.engineEventType = EngineEventType::WINDOW_RESIZE;

				//Logical pixels, it has DPI scaling applied
				////SDL_GetWindowSize(m_window, &logicalW, &logicalH);
				outEvent.windowResizeEvent.extent.logical.width = sdlEvent.window.data1;//This is logical
				outEvent.windowResizeEvent.extent.logical.height = sdlEvent.window.data2;

				 int width, height;
				SDL_GetWindowSizeInPixels(m_sdlWindow, &width, &height);
				int physicalW, physicalH;
				//outEvent.windowResizeEvent.extend.framebuffer.width
				outEvent.windowResizeEvent.extent.framebuffer.width = width;//This is logical
				outEvent.windowResizeEvent.extent.framebuffer.height = height;
	
				m_vulkanRenderDevice->setRecreateVkSurfaceKHR(false);
				m_engineLifeCycleHandler.onWindowResize(outEvent.windowResizeEvent.extent);
				return true;
			}
			break;

			//case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
			//{
			//	assert(false && "SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED not handled");
			//	return true;
			//}
			//break;

			case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
			{
				outEvent.engineEventType = EngineEventType::WINDOW_CLOSE;

				return true;
			}
			break;



			case SDL_EVENT_KEY_DOWN:
			{
				if (sdlEvent.key.scancode < 512 && sdlEvent.key.scancode >= 0)
				{
					outEvent.engineEventType = EngineEventType::KEY_PRESSED;
					m_keyStates[sdlEvent.key.scancode] = true;
					return true;
				}

			}
			break;



			case SDL_EVENT_KEY_UP:
			{

				if (sdlEvent.key.scancode < 512 && sdlEvent.key.scancode >= 0)
				{
					outEvent.engineEventType = EngineEventType::KEY_RELEASED;
					m_keyStates[sdlEvent.key.scancode] = false;
					return true;
				}
			}
			break;

			case SDL_EVENT_MOUSE_BUTTON_DOWN:
			{
				outEvent.engineEventType = EngineEventType::MOUSE_BUTTON_PRESSED;
				outEvent.mouseMoveEvent.x = static_cast<float>(sdlEvent.motion.x);
				outEvent.mouseMoveEvent.y = static_cast<float>(sdlEvent.motion.y);
				outEvent.mouseMoveEvent.xRel = static_cast<float>(sdlEvent.motion.xrel);
				outEvent.mouseMoveEvent.yRel = static_cast<float>(sdlEvent.motion.yrel);
				return true;

			}
			break;




			case SDL_EVENT_MOUSE_MOTION:
			{
				outEvent.engineEventType = EngineEventType::MOUSE_MOVE;
				outEvent.mouseMoveEvent.x = static_cast<float>(sdlEvent.motion.x);
				outEvent.mouseMoveEvent.y = static_cast<float>(sdlEvent.motion.y);
				outEvent.mouseMoveEvent.xRel = static_cast<float>(sdlEvent.motion.xrel);
				outEvent.mouseMoveEvent.yRel = static_cast<float>(sdlEvent.motion.yrel);
				return true;




			}
			break;




			case SDL_EVENT_MOUSE_BUTTON_UP:
			{

				outEvent.engineEventType = EngineEventType::MOUSE_BUTTON_RELEASED;
				outEvent.mouseMoveEvent.x = static_cast<float>(sdlEvent.motion.x);
				outEvent.mouseMoveEvent.y = static_cast<float>(sdlEvent.motion.y);
				outEvent.mouseMoveEvent.xRel = static_cast<float>(sdlEvent.motion.xrel);
				outEvent.mouseMoveEvent.yRel = static_cast<float>(sdlEvent.motion.yrel);
				return true;
				break;
			}

			}


		}

		return false;
	}



	WindowExtent DesktopPlatform::getWindowExtent() const
	{
		WindowExtent windowExtent{};
		auto& logical = windowExtent.logical;
		auto& framebuffer = windowExtent.framebuffer;

		assert(m_sdlWindow != nullptr && "SDL Window is nullptr");

		int logicalWidth{ 0 };
		int logicalHeight{ 0 };

		int framebufferWidth{ 0 };
		int framebufferHeight{ 0 };

		if (!SDL_GetWindowSize(m_sdlWindow, &logicalWidth, &logicalHeight))
		{
			assert(false && "Failed to get logical window size using SDL");
		}

		if (!SDL_GetWindowSizeInPixels(m_sdlWindow, &framebufferWidth, &framebufferHeight))
		{
			assert(false && "Failed to get framebuffer size using SDL");
		}


		logical.width = logicalWidth;
		logical.height = logicalHeight;
		framebuffer.width = framebufferWidth;
		framebuffer.height = framebufferHeight;

		return windowExtent;
	}

	RenderingSystem::IRenderDevice& DesktopPlatform::getRenderDevice()
	{
		return *m_vulkanRenderDevice;
	}

	VkSurfaceKHR DesktopPlatform::createVkSurfaceKHR(VkInstance vkInstance)
	{
		VkSurfaceKHR vkSurfaceKHR{};
		if (!SDL_Vulkan_CreateSurface(m_sdlWindow, vkInstance, nullptr, &vkSurfaceKHR))
		{
			assert(false && "Failed to create Vulkan instance");
		}
		return vkSurfaceKHR;
	}

	void DesktopPlatform::onWindowCreate(const WindowExtent& windowExtent)
	{
		m_engineLifeCycleHandler.onWindowCreate(windowExtent);
	}

}