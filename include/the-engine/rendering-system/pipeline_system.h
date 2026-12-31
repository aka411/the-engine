#pragma once
#include <the-engine/rendering-system/types/rendering_system_handles.h>
#include <the-engine/rendering-system/types/pipeline/pipeline.h>
#include <map>



namespace TheEngine::Platform
{
    class IFileSystem;
    class Path;
}


namespace TheEngine::RenderingSystem
{
    class IPipelineManager;
    class IShaderManager;
    class PipelineSystem
    {

    private:

        IPipelineManager& m_pipelineManager;
        IShaderManager& m_shaderManager;
        Platform::IFileSystem& m_fileSystem;

    public:

        PipelineSystem(IPipelineManager& pipelineManager, IShaderManager& shaderManager, TheEngine::Platform::IFileSystem& fileSystem);
        

  
        ShaderHandle createShaderFromFile(const ShaderPaths& shaderPaths);

        PipelineStateConfiguration loadPipelineConfigFromFile(const TheEngine::Platform::Path& pipelineStateConfigurationPath);
        VertexLayout loadVertexLayoutFromFile(const TheEngine::Platform::Path& vertexLayoutPath);
        RenderOutputConfiguration loadRenderOutputConfigurationFromFile(const TheEngine::Platform::Path& renderOutputConfigurationPath);


        PipelineHandle buildPipeline(const PipelineCreateHelper& pipelineCreateHelper);
        PipelineHandle buildPipeline(const PipelineStateObjectCreateInfo& pipelineStateObjectCreateInfo);
        //PipelineHandle getPipelineHandle(const std::string& name) const;
    };

}