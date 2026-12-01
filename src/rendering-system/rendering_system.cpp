#include <the-engine/rendering-system/rendering_system.h>

#include <the-engine/rendering-system/rhi/i_render_device.h>
#include <the-engine/rendering-system/rhi/i_presentation_system.h>
#include <the-engine/rendering-system/rhi/i_transfer_manager.h>


namespace TheEngine::RenderingSystem
{


	void RenderingSystem::onWindowCreate(const WindowExtent& windowExtent)
	{
		m_renderingSystemState = RenderingSystemState::NOT_READY_TO_RENDER;
		m_renderDevice.waitTillGPUIdle();
		m_windowExtent = windowExtent;
		m_presentationSystem.onWindowCreate(windowExtent);
		m_renderGraph.onWindowResize(windowExtent);
		m_renderingSystemState = RenderingSystemState::READY_TO_RENDER;
	}

	void RenderingSystem::onWindowResize(const WindowExtent& windowExtent)
	{
		m_renderingSystemState = RenderingSystemState::NOT_READY_TO_RENDER;
		m_renderDevice.waitTillGPUIdle();
		m_windowExtent = windowExtent;
		m_presentationSystem.onWindowResize(windowExtent);
		m_renderGraph.onWindowResize(windowExtent);
		m_renderingSystemState = RenderingSystemState::READY_TO_RENDER;
	}

	void RenderingSystem::onWindowDestroy()
	{
		m_renderingSystemState = RenderingSystemState::NOT_READY_TO_RENDER;
		m_renderDevice.waitTillGPUIdle();
	}






	RenderingSystem::RenderingSystem(IRenderDevice& renderDevice, TheEngine::Platform::IFileSystem& filesystem) :

		m_renderDevice(renderDevice),
		m_pipelineSystem(m_renderDevice.getPipelineManager(), m_renderDevice.getShaderManager(), filesystem),
		m_presentationSystem(m_renderDevice.getPresentationSystem()),
		m_renderGraph(m_renderDevice, m_pipelineSystem)
	{





	}


	WindowExtent RenderingSystem::getWindowExtent() const
	{
		return m_windowExtent;
	}

	RenderingSubsystems RenderingSystem::getRenderingSubsystems()
	{
		RenderingSubsystems renderingSubsystems{
			.bufferManager = m_renderDevice.getBufferManager(),
			.transferManager = m_renderDevice.getTransferManager() };

		return renderingSubsystems;
	}


	void RenderingSystem::startRender(void* userPassDataPtr)
	{



		//m_renderDevice.getTransferManager().flush();

		if (m_renderingSystemState != RenderingSystemState::READY_TO_RENDER)
		{
			return;
		}

		m_presentationSystem.startFrame();

		uint32_t frameIndex = m_presentationSystem.getCurrentFrameIndex();

		// tell the device (and its internal managers) to prepare for this frame
		//very important
		//m_renderDevice.beginFrame(frameIndex);



		auto& commandBuffer = m_presentationSystem.getRenderCommandBuffer();

		RenderPassExecuteContext renderPassExecuteContext
		{
			.cmd = commandBuffer,
			.windowExtent = m_windowExtent,
			.userPassDataPtr = userPassDataPtr,

		};







		m_renderGraph.execute(renderPassExecuteContext);




		//Final step
		m_presentationSystem.submitRenderCommandBuffer(commandBuffer);


		m_presentationSystem.endFrame();

	}



	RenderGraph& RenderingSystem::getRenderGraph()
	{
		return m_renderGraph;
	}

}