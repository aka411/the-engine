#include <the-engine/rendering-system/api-backend/vulkan/vulkan_shader_manager.h>
#include <cassert>
#include <the-engine/rendering-system/api-backend/vulkan/utils/vulkan_type_convertors.h>
#include <the-engine/rendering-system/api-backend/vulkan/vulkan_render_device.h>
#include <the-engine/rendering-system/api-backend/vulkan/types/vulkan_profile_limits.h>
#include <the-engine/rendering-system/api-backend/vulkan/vulkan_pipeline_manager.h>

#include <iostream>




namespace TheEngine::RenderingSystem::VulkanBackend
{


    //SPIRV REFLECT
    shaderc_shader_kind getShadercKind(const ShaderStageFlagBit& shaderStageFlagBit)
    {
        switch (shaderStageFlagBit)
        {
        case ShaderStageFlagBit::VERTEX:                  return shaderc_glsl_vertex_shader;
        case ShaderStageFlagBit::FRAGMENT:                return shaderc_glsl_fragment_shader;
        case ShaderStageFlagBit::COMPUTE:                 return shaderc_glsl_compute_shader;
        case ShaderStageFlagBit::GEOMETRY:                return shaderc_glsl_geometry_shader;
        case ShaderStageFlagBit::TESSELLATION_CONTROL:    return shaderc_glsl_tess_control_shader;
        case ShaderStageFlagBit::TESSELLATION_EVALUATION: return shaderc_glsl_tess_evaluation_shader;
        default:
            assert(false && "Unknown shader type encountered!");
            return shaderc_glsl_infer_from_source;
        }
    }



    ResourceType toResourceType(const SpvReflectDescriptorType spvReflectDescriptorType)
    {
        switch (spvReflectDescriptorType)
        {
        case SPV_REFLECT_DESCRIPTOR_TYPE_SAMPLER:
            return ResourceType::SAMPLER;

        case SPV_REFLECT_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER:
            return ResourceType::COMBINED_IMAGE_SAMPLER;

        case SPV_REFLECT_DESCRIPTOR_TYPE_SAMPLED_IMAGE:
            return ResourceType::SAMPLED_IMAGE;

        case SPV_REFLECT_DESCRIPTOR_TYPE_STORAGE_IMAGE:
            return ResourceType::STORAGE_IMAGE;

        case SPV_REFLECT_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER:
            return ResourceType::UNIFORM_TEXEL_BUFFER;

        case SPV_REFLECT_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER:
            return ResourceType::STORAGE_TEXEL_BUFFER;

        case SPV_REFLECT_DESCRIPTOR_TYPE_UNIFORM_BUFFER:
        //case SPV_REFLECT_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC:
            return ResourceType::UNIFORM_BUFFER;

        case SPV_REFLECT_DESCRIPTOR_TYPE_STORAGE_BUFFER:
        //case SPV_REFLECT_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC:
            return ResourceType::STORAGE_BUFFER;

        case SPV_REFLECT_DESCRIPTOR_TYPE_INPUT_ATTACHMENT:
            return ResourceType::INPUT_ATTACHMENT;

        case SPV_REFLECT_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR:
            return ResourceType::ACCELERATION_STRUCTURE;

        default:
            assert(false && "Unknown or Unhandled SpvReflectDescriptorType type");
            return ResourceType::UNKNOWN;
        }

    }









    VkShaderStageFlags toVkShaderStageFlags(const ShaderStageFlags& shaderStageFlags)
    {
        VkShaderStageFlags vkShaderStageFlags{};
        if (shaderStageFlags.hasBit(ShaderStageFlagBit::VERTEX)) vkShaderStageFlags |= VkShaderStageFlagBits::VK_SHADER_STAGE_VERTEX_BIT;
        if (shaderStageFlags.hasBit(ShaderStageFlagBit::FRAGMENT)) vkShaderStageFlags |= VkShaderStageFlagBits::VK_SHADER_STAGE_FRAGMENT_BIT;
        if (shaderStageFlags.hasBit(ShaderStageFlagBit::COMPUTE)) vkShaderStageFlags |= VkShaderStageFlagBits::VK_SHADER_STAGE_COMPUTE_BIT;
        if (shaderStageFlags.hasBit(ShaderStageFlagBit::GEOMETRY)) vkShaderStageFlags |= VkShaderStageFlagBits::VK_SHADER_STAGE_GEOMETRY_BIT;
        if (shaderStageFlags.hasBit(ShaderStageFlagBit::TESSELLATION_CONTROL)) vkShaderStageFlags |= VkShaderStageFlagBits::VK_SHADER_STAGE_TESSELLATION_CONTROL_BIT;
        if (shaderStageFlags.hasBit(ShaderStageFlagBit::TESSELLATION_EVALUATION)) vkShaderStageFlags |= VkShaderStageFlagBits::VK_SHADER_STAGE_TESSELLATION_EVALUATION_BIT;


        return vkShaderStageFlags;
    }


    ResourceFormat toResourceFormat(const SpvImageFormat spvImageFormat)
    {
        switch (spvImageFormat)
        {
        case SpvImageFormat::SpvImageFormatRgba8: return ResourceFormat::RGBA8_UNORM;
            //case SpvImageFormat:::
        }

        return ResourceFormat::UNKNOWN;
    }



    void VulkanShaderManager::compileStringToSpirv(const ShaderStageFlagBit shaderStageFlagBit, const std::string& codeString, std::vector<uint32_t>& resultSpirvCode)
    {



        const shaderc_shader_kind shaderKind = getShadercKind(shaderStageFlagBit);

        const shaderc::SpvCompilationResult module = m_spirvCompiler.CompileGlslToSpv(codeString, shaderKind, "shader", m_compileOptions);

        if (module.GetCompilationStatus() != shaderc_compilation_status_success)
        {
            std::cout << shaderKind << std::endl;
            std::cout << module.GetErrorMessage() << std::endl;

            assert(false && "Failed to compile shader");
        }

        resultSpirvCode.assign(module.cbegin(), module.cend());
    }

    VkShaderModule VulkanShaderManager::createVkShaderModule(const ShaderStageFlags shaderType, std::vector<uint32_t>& spirvCode)
    {

        VkShaderModuleCreateInfo createInfo{};
        createInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
        createInfo.codeSize = spirvCode.size() * sizeof(uint32_t);
        createInfo.pCode = spirvCode.data();

        VkShaderModule shaderModule{};

        if (vkCreateShaderModule(m_vulkanRenderDevice.getVkDevice(), &createInfo, nullptr, &shaderModule) != VK_SUCCESS)
        {
            assert(false && "failed to create shader module!");

        }

        return shaderModule;
    }


    void VulkanShaderManager::reflectPipelineLayout(const ShaderStageFlagBit shaderStageFlagBit, spv_reflect::ShaderModule& spvReflectShaderModule, std::map<uint8_t, std::map<uint16_t, VkDescriptorSetLayoutBinding>>& descriptorBindingMap, ShaderStageFlags& pushConstantShaderStageFlags)
    {
        auto& module = spvReflectShaderModule;

        uint32_t count = 0;

        //spvReflectShaderModule.EnumerateDescriptorSets(&count, nullptr);
        //std::vector<SpvReflectDescriptorSet*> sets(count);
        //spvReflectShaderModule.EnumerateDescriptorSets(&count, sets.data());

        spvReflectShaderModule.EnumerateDescriptorBindings(&count, nullptr);
        std::vector<SpvReflectDescriptorBinding*> enumeratedDescriptorSetBindings(count);
        spvReflectShaderModule.EnumerateDescriptorBindings(&count, enumeratedDescriptorSetBindings.data());

        for (const auto& reflectedBinding : enumeratedDescriptorSetBindings)
        {
            auto& destDescriptorSetLayout = descriptorBindingMap[reflectedBinding->set];
            auto& destBinding = destDescriptorSetLayout[reflectedBinding->binding];



            destBinding.binding = reflectedBinding->binding;
            destBinding.descriptorCount = 0;
            destBinding.stageFlags |= toVkShaderStageFlagBits(shaderStageFlagBit);
            destBinding.descriptorType = static_cast<VkDescriptorType>(reflectedBinding->descriptor_type);//checked spirv reflect matches

            if (reflectedBinding->descriptor_type == SPV_REFLECT_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER ||
                reflectedBinding->descriptor_type == SPV_REFLECT_DESCRIPTOR_TYPE_SAMPLED_IMAGE)
            {
                if (reflectedBinding->type_description->op == SpvOp::SpvOpTypeRuntimeArray ||
                    reflectedBinding->type_description->op == SpvOp::SpvOpTypeArray)
                {

                    assert(reflectedBinding->binding == BINDLESS_COMBINED_SAMPLER_BINDING_POINT && reflectedBinding->set == BINDLESS_COMBINED_SAMPLER_SET_INDEX);
                    destBinding.stageFlags = BINDLESS_COMBINED_SAMPLER_VK_SHADER_STAGES;



                    /*
                    On a reddit post it was said :
                     The GLSL spec makes a distinction between a merely "unsized" array and a "runtime sized" array.
                     It looks like the compiler uses context to choose whether an array is "runtime sized".

                     if we use nonuniformEXT on textures2d. That array turns into an OpTypeRuntimeArray
                     else  arrays end up as OpTypeArray
                    */
                   // destBinding. = ResourceFlags::BINDLESS;
                }

                //destBinding. = toResourceFormat(reflectedBinding->image.image_format);
            }

        }



        spvReflectShaderModule.EnumeratePushConstants(&count, nullptr);
        std::vector<SpvReflectBlockVariable*> enumeratedPushConstant(count);
        spvReflectShaderModule.EnumeratePushConstants(&count, enumeratedPushConstant.data());

        //For some reason push constant layout is a vector
        for (const auto& pushConstant : enumeratedPushConstant)
        {
     
            pushConstantShaderStageFlags |= shaderStageFlagBit;
        }

    }




    VulkanShaderManager::VulkanShaderManager(VulkanRenderDevice& vulkanRenderDevice) :
        m_vulkanRenderDevice(vulkanRenderDevice)
    {
        m_compileOptions.SetTargetSpirv(shaderc_spirv_version_1_6);
        m_compileOptions.SetTargetEnvironment(shaderc_target_env_vulkan, shaderc_env_version_vulkan_1_3);


    }





    VulkanShaderManager::~VulkanShaderManager()
    {
        //static_assert(false && "TODO");
        assert(false && "TODO");
        /*
        for (auto shaderModule : m_vulkanShaderPrograms)
        {

            vkDestroyShaderModule(m_vulkanContext.vkDevice, shaderModule.vertexShader, nullptr);
            vkDestroyShaderModule(m_vulkanContext.vkDevice, shaderModule.fragmentShader, nullptr);
        }
        */
    }



    const ShaderHandle VulkanShaderManager::createShader(const ShaderStageCreateInfoList& shaderStageCreateInfoList)
    {

        VulkanShaderStageList vulkanShaderStageList{};
        std::vector<uint32_t> spirvCode;

        std::map<uint8_t, std::map<uint16_t, VkDescriptorSetLayoutBinding>> descriptorBindingMap;
        ShaderStageFlags pushConstantShaderStageFlags{};

        for (const auto& shaderStageCreateInfo : shaderStageCreateInfoList)
        {

            compileStringToSpirv(shaderStageCreateInfo.shaderStageFlagBit, shaderStageCreateInfo.codeString, spirvCode);

 
            spv_reflect::ShaderModule reflectModule(spirvCode.size() * SPIRV_WORD_SIZE_BYTES, spirvCode.data());


            if (reflectModule.GetResult() != SPV_REFLECT_RESULT_SUCCESS)
            {
                assert(false && "Spirv reflection failed");
            }


            reflectPipelineLayout(shaderStageCreateInfo.shaderStageFlagBit, reflectModule, descriptorBindingMap,pushConstantShaderStageFlags);
        
            VkShaderModule vkShaderModule = createVkShaderModule(shaderStageCreateInfo.shaderStageFlagBit, spirvCode);

            VulkanShaderStage vulkanShaderStage{};
            vulkanShaderStage.vkShaderModule = vkShaderModule;
            vulkanShaderStage.vkShaderStageFlagBit = toVkShaderStageFlagBits(shaderStageCreateInfo.shaderStageFlagBit);
          
            vulkanShaderStageList.pushBack(vulkanShaderStage);
        }




       // m_vulkanRenderDevice
        VkPushConstantRange pushConstantRange{};
        pushConstantRange.offset = PUSH_CONSTANT_ABSOLUTE_OFFSET;
        pushConstantRange.size = PUSH_CONSTANT_MAX_SIZE;
        pushConstantRange.stageFlags = toVkShaderStageFlags(pushConstantShaderStageFlags);


        VulkanShaderObject vulkanShaderObject{};


        vulkanShaderObject.vkPipelineLayout = m_vulkanRenderDevice.getVulkanDescriptorSetManager().createVkPipelineLayout(descriptorBindingMap, pushConstantRange);
        vulkanShaderObject.vulkanShaderStageList = vulkanShaderStageList;//Copy construtor created?
        vulkanShaderObject.pushConstantVkShaderStageFlags = pushConstantRange.stageFlags;

        ShaderHandle shaderHandle{};
        shaderHandle.id = m_vulkanShaderObjects.addItem(vulkanShaderObject);

        return shaderHandle;
    }







    void VulkanShaderManager::destroyShader(const ShaderHandle shaderHandle)
    {
        assert(false && "TODO");
    }


    const VulkanShaderObject VulkanShaderManager::getVulkanShader(const ShaderHandle& shaderHandle) const
    {

        if (m_vulkanShaderObjects.size() < shaderHandle.id)
        {
            assert(false && "Invalid ShaderHandle");

        }

        return m_vulkanShaderObjects[shaderHandle.id];
    }


}