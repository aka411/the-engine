#pragma once
#include <the-engine/platform/types/input_system_data_structures.h>
#include <the-engine/rendering-system/rhi/i_render_device.h>
#include <the-engine/platform/i_file_system.h>

namespace TheEngine::Platform
{

	class IPlatform : public IFileSystem
	{
	private:

		std::vector<EngineEvent> m_inputQueue;
		bool m_keyStates[512]{ false };

	public:

		IPlatform() = default;
		virtual ~IPlatform() = default;

		// FileSystem System
		//virtual File open(const Path& path) = 0;
		//virtual size_t getFileSize(const Path& path) = 0;


		//Input System
		virtual bool isKeyPressed(int keycode) = 0;
		virtual bool pollEvent(EngineEvent& outEvent) = 0;


		//Window System
		virtual WindowExtent getWindowExtent() const = 0;
		virtual RenderingSystem::IRenderDevice& getRenderDevice() = 0;

	};

}