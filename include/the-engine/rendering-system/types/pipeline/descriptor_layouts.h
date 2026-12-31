#pragma once
#include <cstdint>
#include <the-engine/rendering-system/types/resource.h>
#include <the-engine/utils/stack_vector.h>
#include <the-engine/rendering-system/types/pipeline/pipeline_data_structures.h>
#include <the-engine/rendering-system/types/texture.h>
#include <cstddef>


namespace TheEngine::RenderingSystem
{





    struct DescriptorBinding
    {
        uint32_t binding{ 0 };//  shader layout(binding = N)

        ResourceType type{ ResourceType ::UNKNOWN};
        ResourceFlags resourceFlags{ ResourceFlags::NONE};
        ShaderStageFlags shaderStageFlags{};

        ResourceFormat format{ ResourceFormat::UNKNOWN };
        TextureType textureType{ TextureType::UNKNOWN}; //valid only if ResourceType allows
        uint32_t count{ 1 };
    };




    class DescriptorSetLayout
    {
    private:

        static constexpr size_t MAX_BINDINGS_PER_SET{7}; //Arbitary as i have not consulted the specs in vulkan 1.3

        StackVector<DescriptorBinding, MAX_BINDINGS_PER_SET> m_bindings;


    public:

        DescriptorSetLayout() = default;

        DescriptorSetLayout& addBinding(DescriptorBinding& descriptorBinding)
        {
            m_bindings.pushBack(descriptorBinding);
            return *this;
        }
        const StackVector<DescriptorBinding, MAX_BINDINGS_PER_SET>& getBindings() const
        {
            return m_bindings;
        }
    };



}
