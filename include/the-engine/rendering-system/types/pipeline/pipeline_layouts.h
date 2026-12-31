#pragma once
#include <the-engine/utils/stack_vector.h>
#include  <the-engine/rendering-system/types/pipeline/descriptor_layouts.h>

namespace TheEngine::RenderingSystem
{


    struct PushConstantLayout
    {
        uint32_t offset{ 0 };
        uint32_t size{ 128 }; //Minimum Guranteed size as per Vulkan 1.3 spec
        ShaderStageFlags shaderStageFlags{};
    };

    struct PipelineLayout
    {
        static const size_t MAX_NUMBER_OF_DESCRIPTOR_SETS{ 4 };
        StackVector<DescriptorSetLayout, MAX_NUMBER_OF_DESCRIPTOR_SETS> descriptorSetLayouts;
        PushConstantLayout pushConstantLayout{};

    };



}