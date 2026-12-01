#pragma once
#include <the-engine/rendering-system/types/rendering_system_handles.h>
#include <the-engine/rendering-system/types/pipeline/pipeline.h>


namespace TheEngine::RenderingSystem
{

	class IPipelineManager
	{
	private:

	public:

		//virtual PipelineHandle createPipeline(const PipelineCreateHelper& pipelineCreateHelper) = 0;
		virtual PipelineHandle createPipeline(const PipelineStateObjectCreateInfo& pipelineStateObjectCreateInfo) = 0;


	};



}