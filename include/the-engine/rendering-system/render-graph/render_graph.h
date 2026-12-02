#pragma once
#include <the-engine/rendering-system/render-graph/render_graph_builder.h>
#include  <the-engine/rendering-system/render-graph/i_render_graph_node.h>
#include <the-engine/core/engine_core_data_types.h>
#include <memory>
#include <vector>

using RenderGraphNodeId = size_t;

namespace TheEngine::RenderingSystem
{
	class RenderingSystem;
	class RenderGraph
	{
	private:

		RenderGraphResources m_renderGraphResources;
		RenderGraphBuilder m_renderGraphBuilder;
		IRenderDevice& m_renderDevice;

		WindowExtent m_windowExtent{ .logical = {32,32},.framebuffer = {32,32} };
		
		std::vector<std::unique_ptr<IRenderGraphNode>> m_renderGraphNodes;

		friend RenderingSystem;
		void onWindowResize(const WindowExtent& extent);

	public:

		RenderGraph(IRenderDevice& renderDevice, PipelineSystem& pipelineSystem);


		void addPass(std::unique_ptr<IRenderGraphNode>&& renderGraphNode);

		void compile();

		void execute(RenderPassExecuteContext& renderPassExecuteContext);
	};





}