#include <the-engine/rendering-system/render-graph/render_graph.h>
#include <the-engine/rendering-system/rhi/i_render_device.h>
#include <the-engine/rendering-system/rhi/i_texture_manager.h>

namespace TheEngine::RenderingSystem
{


	void RenderGraph::onWindowResize(const WindowExtent& extent)
	{
		m_windowExtent = extent;
		m_renderGraphBuilder.m_windowExtent = extent;
	
		//Note : This method assumes the caller has made sure all work submitted using 
		// all these resources here are completed, ie waitGPUIdle() was called

		for (const auto texturehandle : m_renderGraphResources.textureHandles)
		{
			m_renderDevice.getTextureManager().destroyTexture(texturehandle);
		}

		m_renderGraphResources.textureHandles.clear();

		for (auto& renderGraphTextureCreateInfo : m_renderGraphResources.renderGraphTextureCreateInfos)
		{

		
			auto& desc = renderGraphTextureCreateInfo.textureCreateInfo.desc;

			switch (renderGraphTextureCreateInfo.resizeParameters.resizingMode)
			{
			case ResizingMode::ABSOLUTE:
			{
				//Do nothing
				break;
			}

			case ResizingMode::RELATIVE_FRAMEBUFFER:
			{
				const float multiplier = renderGraphTextureCreateInfo.resizeParameters.relativeMultiplier;
				desc.width = extent.framebuffer.width * multiplier;
				desc.height = extent.framebuffer.height * multiplier;
				break;
			}
			case ResizingMode::MATCH_FRAMEBUFFER:
			{
				desc.width = extent.framebuffer.width;
				desc.height = extent.framebuffer.height;
				break;
			}

			}



		}



	
		for (size_t i =0; i < m_renderGraphResources.renderGraphTextureCreateInfos.size(); ++i)
		{
			const auto& renderGraphTextureCreateInfo = m_renderGraphResources.renderGraphTextureCreateInfos[i];
	
			const auto textureId = m_renderDevice.getTextureManager().createTexture(renderGraphTextureCreateInfo.textureCreateInfo);
			m_renderGraphResources.textureHandles.push_back(textureId);
			m_renderGraphResources.virtualToRealTextureResources[i] = i;
	
		}
	}



	RenderGraph::RenderGraph(IRenderDevice& renderDevice, PipelineSystem& pipelineSystem):
		m_renderDevice(renderDevice),
		m_renderGraphBuilder(renderDevice, pipelineSystem, m_renderGraphResources)
	{

	}


	void RenderGraph::addPass(std::unique_ptr<IRenderGraphNode>&& renderGraphNode)
	{
		m_renderGraphNodes.push_back(std::move(renderGraphNode));
	}

	void RenderGraph::compile()
	{
		m_renderGraphBuilder.m_windowExtent = m_windowExtent;

		for (auto& node : m_renderGraphNodes)
		{
			node->setUp(m_renderGraphBuilder);
		}

		for (size_t i = 0; i < m_renderGraphResources.renderGraphTextureCreateInfos.size(); ++i)
		{
			const auto& renderGraphTextureCreateInfo = m_renderGraphResources.renderGraphTextureCreateInfos[i];

			const auto textureId = m_renderDevice.getTextureManager().createTexture(renderGraphTextureCreateInfo.textureCreateInfo);
			m_renderGraphResources.textureHandles.push_back(textureId);
			m_renderGraphResources.virtualToRealTextureResources[i] = i;
		}

	}

	void RenderGraph::execute(RenderPassExecuteContext& renderPassExecuteContext)
	{
		for (auto& node : m_renderGraphNodes)
		{
			node->execute(renderPassExecuteContext,m_renderGraphResources);
		}


	}
	

}