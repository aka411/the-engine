#include <the-engine/rendering-system/pipeline_system.h>
#include <the-engine/platform/i_file_system.h>
#include <the-engine/rendering-system/rhi/i_pipeline_manager.h>
#include <the-engine/rendering-system/rhi/i_shader_manager.h>
#include <the-engine/rendering-system/pipeline-loader/pipeline_state_loader.h>
#include <the-engine/rendering-system/pipeline-loader/vertex_layout_loader.h>
#include <the-engine/rendering-system/pipeline-loader/render_output_loader.h>

#include <string_view>

namespace TheEngine::RenderingSystem
{



	PipelineSystem::PipelineSystem(IPipelineManager& pipelineManager, IShaderManager& shaderManager, TheEngine::Platform::IFileSystem& fileSystem) :
		m_pipelineManager(pipelineManager),
		m_shaderManager(shaderManager),
		m_fileSystem(fileSystem)
	{

	}

	ShaderHandle PipelineSystem::createShaderFromFile(const ShaderPaths& shaderPaths)
	{
		ShaderStageCreateInfoList shaderStageCreateInfoList{};
		for (const auto& shaderPath : shaderPaths)
		{
			
			const auto file = m_fileSystem.open(shaderPath.path);

			ShaderStageCreateInfo shaderStageCreateInfo{};
			shaderStageCreateInfo.shaderStageFlagBit = shaderPath.shaderStageFlagBit;
			shaderStageCreateInfo.codeString = std::string(reinterpret_cast<const char*>(file.data()), file.size());
	
			shaderStageCreateInfoList.pushBack(shaderStageCreateInfo);
		}

		return m_shaderManager.createShader(shaderStageCreateInfoList);
	}


	PipelineStateConfiguration PipelineSystem::loadPipelineConfigFromFile(const TheEngine::Platform::Path& pipelineStateConfigurationPath)
	{

		auto file = m_fileSystem.open(pipelineStateConfigurationPath);

		//Android NDK cant seem to convert std::byte to char*
		std::string_view jsonView(reinterpret_cast<const char*>(file.begin()), file.size());
		auto json = nlohmann::json::parse(jsonView);


		PipelineStateConfiguration pipelineStateConfiguration{};

		from_json(json, pipelineStateConfiguration);

		return pipelineStateConfiguration;
	}

	VertexLayout PipelineSystem::loadVertexLayoutFromFile(const TheEngine::Platform::Path& vertexLayoutPath)
	{
		const auto file = m_fileSystem.open(vertexLayoutPath);

		//Android NDK cant seem to convert std::byte to char*
		std::string_view jsonView(reinterpret_cast<const char*>(file.begin()), file.size());
		auto json = nlohmann::json::parse(jsonView);

		VertexLayout vertexLayout{};

		from_json(json, vertexLayout);


		return vertexLayout;
	}

	RenderOutputConfiguration PipelineSystem::loadRenderOutputConfigurationFromFile(const TheEngine::Platform::Path& renderOutputConfigurationPath)
	{

		const auto file = m_fileSystem.open(renderOutputConfigurationPath);

		std::string_view jsonView(reinterpret_cast<const char*>(file.begin()), file.size());
		auto json = nlohmann::json::parse(jsonView);

		RenderOutputConfiguration renderOutputConfiguration{};

		from_json(json, renderOutputConfiguration);

		return renderOutputConfiguration;
	}

	PipelineHandle PipelineSystem::buildPipeline(const PipelineCreateHelper& pipelineCreateHelper)
	{
		PipelineStateObjectCreateInfo pipelineStateObjectCreateInfo{};
		pipelineStateObjectCreateInfo.shaderHandle = createShaderFromFile(pipelineCreateHelper.m_shaderPaths);
		pipelineStateObjectCreateInfo.vertexLayout = loadVertexLayoutFromFile(pipelineCreateHelper.m_vertexLayoutPath);
		pipelineStateObjectCreateInfo.renderOutputConfiguration = loadRenderOutputConfigurationFromFile(pipelineCreateHelper.m_renderOutputConfigurationPath);
		pipelineStateObjectCreateInfo.pipelineStateConfiguration = loadPipelineConfigFromFile(pipelineCreateHelper.m_pipelineStateConfigurationPath);
		
		return buildPipeline(pipelineStateObjectCreateInfo);
	}

	PipelineHandle PipelineSystem::buildPipeline(const PipelineStateObjectCreateInfo& pipelineStateObjectCreateInfo)
	{
		return m_pipelineManager.createPipeline(pipelineStateObjectCreateInfo);
	}

}