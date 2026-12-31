#pragma once

#include <unordered_map>
#include <vector>
#include <functional>
#include <the-engine/core/engine_core_data_types.h>
#include <the-engine/rendering-system/types/texture.h>
#include <the-engine/rendering-system/types/rendering_system_handles.h>
#include <the-engine/rendering-system/types/pipeline/pipeline.h>

namespace TheEngine::RenderingSystem
{


    enum class ResizingMode
    {
        ABSOLUTE,
        RELATIVE_FRAMEBUFFER,
        MATCH_FRAMEBUFFER
    };

    struct ResizeParameters
    {
        ResizingMode resizingMode{ ResizingMode::MATCH_FRAMEBUFFER };
        float relativeMultiplier{ 1.0f };
    };

    struct RenderGraphTextureCreateInfo
    {
        ResizeParameters resizeParameters{};
        TextureCreateInfo textureCreateInfo{};
    };


    template<typename Tag>
    struct VirtualResourceHandle
    {
        size_t id{ 0 };
    };

    using VirtualTextureId = VirtualResourceHandle<struct VirtualTextureTag>;





    class RenderGraph;
    class RenderGraphBuilder;
    struct RenderGraphResources
    {
        struct string_hash {
            using is_transparent = void;
            [[nodiscard]] size_t operator()(const char* txt) const {
                return std::hash<std::string_view>{}(txt);
            }
            [[nodiscard]] size_t operator()(std::string_view txt) const {
                return std::hash<std::string_view>{}(txt);
            }
            [[nodiscard]] size_t operator()(const std::string& txt) const {
                return std::hash<std::string>{}(txt);
            }
        };
    private:
        friend RenderGraph;
        friend RenderGraphBuilder;
        std::unordered_map<std::string, VirtualTextureId, string_hash, std::equal_to<>> virtualTextureResources;
        std::unordered_map</*VirtualTextureId*/size_t, size_t> virtualToRealTextureResources;

        //Unique only
        //Index is used to map to virtual handle
        std::vector<RenderGraphTextureCreateInfo> renderGraphTextureCreateInfos;
        std::vector<TextureHandle> textureHandles;


    public:

        TextureHandle getTextureHandle(const VirtualTextureId virtualTextureId) const
        {
            assert(virtualTextureId.id < textureHandles.size());
            return textureHandles[virtualToRealTextureResources.at(virtualTextureId.id)];
        }

        TextureHandle getTextureHandle(const std::string_view name) const
        {
            const auto& it = virtualTextureResources.find(name);
            assert(it != virtualTextureResources.end());
            return getTextureHandle(it->second);
        }

    };


    class ICommandBuffer;
    struct RenderPassExecuteContext
    {
        ICommandBuffer& cmd;
        WindowExtent windowExtent{};
        void* userPassDataPtr{ nullptr };
    };

}







namespace TheEngine::RenderingSystem
{
    class IRenderDevice;
    class PipelineSystem;
    class RenderGraphBuilder
    {

    private:
        friend RenderGraph;
        IRenderDevice& m_renderDevice;
        RenderGraphResources& m_renderGraphResources;

        PipelineSystem& m_pipelineSystem;
        WindowExtent m_windowExtent{};

    public:

        RenderGraphBuilder(IRenderDevice& renderDevice, PipelineSystem& pipelineSystem, RenderGraphResources& renderGraphResources);

        WindowExtent getWindowExtent() const;

        void createTexture(const std::string_view name, RenderGraphTextureCreateInfo& renderGraphTextureCreateInfo);

        VirtualTextureId readTexture(const std::string_view name);
        VirtualTextureId writeTexture(const std::string_view name);

        void writeSwapChainImage();

        PipelineHandle buildPipeline(const PipelineCreateHelper& pipelineCreateHelper);



    };


    using ExecuteFunc = std::function<void(RenderPassExecuteContext&)>;
    using SetupFunc = std::function<ExecuteFunc(const WindowExtent& windowExtent, RenderGraphBuilder&)>;


}