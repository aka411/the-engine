#pragma once
#include <the-engine/core/engine_core_data_types.h>
#include <the-engine/rendering-system/pipeline_system.h>
#include  <the-engine/rendering-system/render-graph/render_graph.h>
#include <the-engine/rendering-system/rhi/i_buffer_manager.h>
#include <the-engine/rendering-system/rhi/i_transfer_manager.h>

namespace TheEngine::Platform
{
	class IFileSystem;
}

namespace TheEngine
{
	class Engine;
}

namespace TheEngine::RenderingSystem
{

	class IPresentationSystem;
	class IRenderDevice;

	struct RenderingSubsystems
	{
		IBufferManager& bufferManager;
		ITransferManager& transferManager;
	};

	class RenderingSystem
	{

	private:

		IRenderDevice& m_renderDevice;
		IPresentationSystem& m_presentationSystem;


		PipelineSystem m_pipelineSystem;


		RenderGraph m_renderGraph;

		enum class RenderingSystemState
		{
			READY_TO_RENDER,
			NOT_READY_TO_RENDER
		};

		RenderingSystemState m_renderingSystemState{ RenderingSystemState::NOT_READY_TO_RENDER};


		WindowExtent m_windowExtent{};

	protected:

		friend class ::TheEngine::Engine;
		//friend class Engine;
		void onWindowCreate(const WindowExtent& windowExtent);
		void onWindowResize(const WindowExtent& windowExtent);
		void onWindowDestroy();

	public:


		RenderingSystem(IRenderDevice& renderDevice, TheEngine::Platform::IFileSystem& filesystem);

		~RenderingSystem() = default;



		WindowExtent getWindowExtent() const;
		RenderingSubsystems getRenderingSubsystems();

		void startRender(void* userPassDataPtr);

		RenderGraph& getRenderGraph();


	};





}