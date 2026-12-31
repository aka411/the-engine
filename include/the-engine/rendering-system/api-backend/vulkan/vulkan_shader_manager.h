#pragma once
#include <map>

#include <the-engine/rendering-system/rhi/i_shader_manager.h>
#include <the-engine/rendering-system/types/rendering_system_handles.h>
#include <volk.h>
#include <shaderc/shaderc.hpp>
#include <the-engine/utils/stack_vector.h>
#include <the-engine/utils/slot_vector.h>
#include <spirv_reflect.h>
#include <the-engine/rendering-system/types/pipeline/descriptor_layouts.h>
#include <the-engine/rendering-system/types/pipeline/pipeline_layouts.h>


namespace TheEngine::RenderingSystem::VulkanBackend
{




	struct VulkanShaderStage
	{
		VkShaderModule vkShaderModule{};
		VkShaderStageFlagBits vkShaderStageFlagBit{};
	};




	using VulkanShaderStageList = StackVector<VulkanShaderStage, 10>;

	struct VulkanShaderObject
	{
		VulkanShaderStageList vulkanShaderStageList{};
		VkPipelineLayout vkPipelineLayout{};
		VkShaderStageFlags pushConstantVkShaderStageFlags{};
	};


	class VulkanRenderDevice;
	class VulkanShaderManager final : public IShaderManager
	{

	private:

		VulkanRenderDevice& m_vulkanRenderDevice;

		static constexpr size_t SPIRV_WORD_SIZE_BYTES{sizeof(uint32_t)};
		shaderc::Compiler m_spirvCompiler;
		shaderc::CompileOptions m_compileOptions;


		SlotVector<VulkanShaderObject> m_vulkanShaderObjects;


		void compileStringToSpirv(const ShaderStageFlagBit shaderStageFlagBit, const std::string& codeString, std::vector<uint32_t>& resultSpirvCode);
		VkShaderModule createVkShaderModule(const ShaderStageFlags shaderType, std::vector<uint32_t>& spirvCode);

		void reflectPipelineLayout(const ShaderStageFlagBit shaderStageFlagBit, spv_reflect::ShaderModule& spvReflectShaderModule, std::map<uint8_t, std::map<uint16_t, VkDescriptorSetLayoutBinding>>& descriptorBindingMap, ShaderStageFlags& pushConstantShaderStageFlags);

	public:

		VulkanShaderManager(VulkanRenderDevice& vulkanRenderDevice);

		~VulkanShaderManager();

		const ShaderHandle createShader(const ShaderStageCreateInfoList& shaderStageCreateInfoList) override;
		void destroyShader(const ShaderHandle shaderHandle) override;

		//Vulkan Specific Methods
		const VulkanShaderObject getVulkanShader(const ShaderHandle& shaderHandle) const;
		//VulkanShader getVulkanShader(const std::string& shaderName) const;


	};



}