#pragma once
#include <cstdint>
#include <the-engine/rendering-system/types/resource.h>
#include <the-engine/utils/stack_vector.h>

namespace TheEngine::RenderingSystem
{

    struct VertexBufferBinding 
    {
        uint32_t binding{ 0 };
        uint32_t stride{ 0 };
        bool isInstanced{ false };
    };


    //This we need to specify not reflectable from shader
    struct VertexAttribute
    {
        uint32_t binding{ 0 };    // Which buffer slot
        uint32_t location{ 0 };   // layout(location = X)

        ResourceFormat format{ ResourceFormat::UNKNOWN };
        uint32_t offset{ 0 };     // Offset in bytes
    };




    class VertexLayout
    {
    private:

        StackVector<VertexBufferBinding, 16> m_bindings;
        StackVector<VertexAttribute, 32> m_attributes;


    public:


        VertexLayout() = default;

        void addBinding(uint32_t binding, uint32_t stride, bool isInstanced = false)
        {
            m_bindings.pushBack({.binding= binding ,.stride= stride ,.isInstanced = isInstanced });
        }
        void addAttribute(uint32_t binding, uint32_t location, ResourceFormat format, uint32_t offset)
        {
            m_attributes.pushBack({.binding=binding,.location=location,.format = format ,.offset = offset });
        }



        // Getters 
        const  StackVector<VertexBufferBinding, 16>& getVertexBufferBindings() const
        {
            return m_bindings;
        }
        const StackVector<VertexAttribute, 32>& getVertexAttributes() const
        {
            return m_attributes;
        }


    };


}