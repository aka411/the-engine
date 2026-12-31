#include <the-engine/rendering-system/render-graph/render_graph_builder.h>
#include <the-engine/rendering-system/rhi/i_render_device.h>
#include <the-engine/rendering-system/pipeline_system.h>

namespace TheEngine::RenderingSystem
{



	RenderGraphBuilder::RenderGraphBuilder(IRenderDevice& renderDevice, PipelineSystem& pipelineSystem, RenderGraphResources& renderGraphResources) :
		m_renderDevice(renderDevice),
		m_pipelineSystem(pipelineSystem),
		m_renderGraphResources(renderGraphResources)
	{


	}


	WindowExtent RenderGraphBuilder::getWindowExtent() const
	{
		return m_windowExtent;
	}


	void RenderGraphBuilder::createTexture(const std::string_view name, RenderGraphTextureCreateInfo& renderGraphTextureCreateInfo)
	{
		VirtualTextureId virtualTextureId{.id = m_renderGraphResources.renderGraphTextureCreateInfos.size()};
		m_renderGraphResources.virtualTextureResources.emplace(name, virtualTextureId);
		m_renderGraphResources.renderGraphTextureCreateInfos.push_back(renderGraphTextureCreateInfo);
	}

	VirtualTextureId RenderGraphBuilder::readTexture(const std::string_view name)
	{
		 auto it = m_renderGraphResources.virtualTextureResources.find(name);
		 assert(it != m_renderGraphResources.virtualTextureResources.end());
		 return it->second;
	}

	VirtualTextureId RenderGraphBuilder::writeTexture(const std::string_view name)
	{
		auto it = m_renderGraphResources.virtualTextureResources.find(name);
		assert(it != m_renderGraphResources.virtualTextureResources.end());
		return it->second;
	}

	void RenderGraphBuilder::writeSwapChainImage()
	{
		assert(false && "not sure if needed");
	}

	PipelineHandle RenderGraphBuilder::buildPipeline(const PipelineCreateHelper& pipelineCreateHelper)
	{
		return m_pipelineSystem.buildPipeline(pipelineCreateHelper);
	}

}