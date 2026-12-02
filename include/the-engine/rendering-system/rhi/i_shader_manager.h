#pragma once
#include <string>
#include <the-engine/rendering-system/types/rendering_system_handles.h>
#include <the-engine/rendering-system/types/pipeline/pipeline_data_structures.h>
#include <the-engine/utils/stack_vector.h>




namespace TheEngine::RenderingSystem
{
	


	struct ShaderStageCreateInfo
	{
		ShaderStageFlagBit shaderStageFlagBit{ ShaderStageFlagBit::NONE};
		std::string codeString;	
	};
	using ShaderStageCreateInfoList = StackVector<ShaderStageCreateInfo, 10>;



	class IShaderManager
	{
	private:


	public:

		virtual ~IShaderManager() = default;
		virtual const ShaderHandle createShader(const ShaderStageCreateInfoList& shaderStageCreateInfoList) = 0;
		virtual void destroyShader(const ShaderHandle shaderHandle) = 0;

	};

}