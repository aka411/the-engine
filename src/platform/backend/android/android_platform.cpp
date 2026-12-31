#include <the-engine/platform/backend/android/android_platform.h>
#include <the-engine/platform/backend/android/android_file_system.h>
#include <the-engine/platform/backend/android/android_vulkan_window.h>

#include <game-activity/native_app_glue/android_native_app_glue.h>

namespace TheEngine::Platform
{


	AndroidPlatform::AndroidPlatform(EngineLifeCycleHandler& engineLifeCycleHandler):
		m_androidFileSystem(),
		m_androidInputSystem(),
		m_androidVulkanWindow(engineLifeCycleHandler)
	{

	}

	AndroidPlatform::~AndroidPlatform()
	{

	}

		// FileSystem System
	File AndroidPlatform::open(const Path& path)
	{
		return m_androidFileSystem.open(path);
	}

	size_t AndroidPlatform::getFileSize(const Path& path)
	{
		return m_androidFileSystem.getFileSize(path);
	}


		//Input System
	bool AndroidPlatform::isKeyPressed(int keycode)
	{
		return false;
	}

	bool AndroidPlatform::pollEvent(EngineEvent& outEvent) 
	{
		return false;
	}

	//Window System
	WindowExtent AndroidPlatform::getWindowExtent() const
	{
		return m_androidVulkanWindow.getWindowExtent();
	}

	RenderingSystem::IRenderDevice& AndroidPlatform::getRenderDevice()
	{
		return m_androidVulkanWindow.getRenderDevice();
	}

	void AndroidPlatform::setAndroidApp(android_app& androidApp)
	{
		m_androidFileSystem.setAAssetManager(*androidApp.activity->assetManager);
		m_androidVulkanWindow.setAndroidApp(androidApp);
	}

	void AndroidPlatform::passInAndroidInputBuffer(android_input_buffer* inputBuffer)
	{
		m_androidInputSystem.passInAndroidInputBuffer(inputBuffer);
	}

	void AndroidPlatform::handleCmd(const int32_t cmd)
	{
		m_androidVulkanWindow.handleCmd(cmd);
	}
}