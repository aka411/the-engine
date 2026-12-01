#pragma once
#include <the-engine/rendering-system/types/pipeline/pipeline_data_structures.h>
#include <the-engine/utils/stack_vector.h>
#include <the-engine/rendering-system/types/texture.h>
#include <the-engine/rendering-system/types/rendering_system_handles.h>
#include <the-engine/rendering-system/types/pipeline/pipeline_layouts.h>
#include <the-engine/rendering-system/types/pipeline/vertex_layout.h>
#include <the-engine/platform/types/path.h>

namespace TheEngine::RenderingSystem
{




    struct StencilFaceState
    {
        StencilOp failOp{ StencilOp::KEEP };
        StencilOp passOp{ StencilOp::KEEP };      // If stencil AND depth test pass
        StencilOp depthFailOp{ StencilOp::KEEP }; // If stencil passes but depth fails
        CompareOp compareOp{ CompareOp::ALWAYS };

        uint32_t compareMask{ 0xFF };
        uint32_t writeMask{ 0xFF };
        uint32_t reference{ 0 };
    };



    struct RenderTargetFormat
    {
        ResourceFormat colorFormat{ ResourceFormat::UNKNOWN };
        // bool alphaBlending = false;

         //to handle resize
        float scaleX{ 1.0f }; // 1.0 = Full Window Width
        float scaleY{ 1.0f };
        bool sizeRelativeToWindow{ true };

        SampleCountBit sampleCountBit{ SampleCountBit::SAMPLE_COUNT_1_BIT };
    };

    struct ColorAttachmentBlendState
    {
        bool blendEnable{ false };


        BlendFactor srcColorBlendFactor{ BlendFactor::ONE };
        BlendFactor dstColorBlendFactor{ BlendFactor::ZERO };
        BlendOp colorBlendOp{ BlendOp::ADD };


        BlendFactor srcAlphaBlendFactor{ BlendFactor::ONE };
        BlendFactor dstAlphaBlendFactor{ BlendFactor::ZERO };
        BlendOp alphaBlendOp{ BlendOp::ADD };

        ColorComponentFlags colorWriteMask{ ColorComponentFlags::ALL };
    };

    struct RenderOutputConfiguration
    {
        // The index in this vector = The Attachment Slot (0, 1, 2...)
        StackVector<RenderTargetFormat, 8> colorAttachments;
        StackVector<ColorAttachmentBlendState, 8> colorAttachmentBlendStates;

        RenderTargetFormat depthStencilAttachment;
        bool hasDepth{ false };
        bool hasStencil{ false };
    };




    struct DepthStencilState
    {
        bool depthTestEnable{ true };
        bool depthWriteEnable{ true };
        CompareOp depthCompareOp{ CompareOp::LESS };

        bool stencilTestEnable{ false };

        StencilFaceState stencilFront;
        StencilFaceState stencilBack;


    };



    struct RasterizerState
    {
        CullMode cullMode{ CullMode::BACK };
        FillMode fillMode{ FillMode::SOLID };
        FrontFace frontFace{ FrontFace::COUNTER_CLOCKWISE };

        float lineWidth{ 1.0f }; 

        bool rasterizerDiscardEnable{ false };

        bool depthClampEnable{ false };
        bool depthBiasEnable{ false };
        float depthBiasConstant{ 0.0f };
        float depthBiasSlopeFactor{ 0.0f };
        float depthBiasClamp{ 0.0f };
    };



    struct MultisampleState
    {
        SampleCountBit sampleCountBit{ SampleCountBit::SAMPLE_COUNT_1_BIT };


        bool sampleShadingEnable{ false };
        float minSampleShading{ 1.0f }; // 0.0 to 1.0

        bool alphaToCoverageEnable{ false };
        bool alphaToOneEnable{ false };

    };







    struct PipelineStateConfiguration
    {

        RasterizerState rasterizerState{};
        DepthStencilState depthStencilState{};

        MultisampleState multisampleState{};


        PrimitiveTopology topology{ PrimitiveTopology::TRIANGLES };
    };





    struct PipelineStateObjectCreateInfo
    {

        ShaderHandle shaderHandle{};// User

        VertexLayout vertexLayout{};// User Defined
        PipelineLayout pipelineLayout{};//Fully Shader Reflection

        PipelineStateConfiguration pipelineStateConfiguration{};// User defined

        //frame buffer equivalent
        RenderOutputConfiguration renderOutputConfiguration{};// User defined
    };




    struct ShaderPath
    {
        ShaderStageFlagBit shaderStageFlagBit{ ShaderStageFlagBit::NONE};
        TheEngine::Platform::Path path{};
    };
    using ShaderPaths = StackVector<ShaderPath, 10>;

    class PipelineSystem;
    class PipelineCreateHelper
    {
    private:
        friend PipelineSystem;
        ShaderPaths m_shaderPaths;

        TheEngine::Platform::Path m_vertexLayoutPath;
        TheEngine::Platform::Path m_pipelineLayoutPath;

        TheEngine::Platform::Path m_pipelineStateConfigurationPath;
        TheEngine::Platform::Path m_renderOutputConfigurationPath;

    public:

        PipelineCreateHelper() = default;

        PipelineCreateHelper& addShaderPath(const ShaderStageFlagBit shaderStageFlagBit, const TheEngine::Platform::Path& path)
        {
             m_shaderPaths.pushBack({ shaderStageFlagBit ,path});
             return *this;
        };

        PipelineCreateHelper& setVertexLayout(const TheEngine::Platform::Path& path)
        {
            m_vertexLayoutPath = path;
            return *this;
        };

        PipelineCreateHelper& setPipelineLayout(const TheEngine::Platform::Path& path)
        {
            assert(false && "We use shader Reflection for this");
            m_pipelineLayoutPath = path;
            return *this;
        }

        PipelineCreateHelper& setPipelineStateConfiguration(const TheEngine::Platform::Path& path)
        {
            m_pipelineStateConfigurationPath = path;
            return *this;
        }
        PipelineCreateHelper& setRenderOutputConfiguration(const TheEngine::Platform::Path& path)
        {
            m_renderOutputConfigurationPath = path;
            return *this;
        };

    };


}