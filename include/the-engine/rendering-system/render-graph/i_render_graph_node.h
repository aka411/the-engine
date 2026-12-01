#pragma once 
#include <the-engine/rendering-system/render-graph/render_graph_builder.h>

namespace TheEngine::RenderingSystem
{

	class IRenderGraphNode
	{


	private:

	public:

		virtual ~IRenderGraphNode() = default;

		virtual void setUp(RenderGraphBuilder& builder) = 0;
		virtual void execute(RenderPassExecuteContext& ctx, RenderGraphResources& renderGraphResources) = 0;

	};

}