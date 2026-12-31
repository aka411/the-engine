#pragma once
#include <memory>
#include <the-engine/core/engine_core_data_types.h>


namespace TheEngine::RenderingSystem
{

	class IBufferManager;
	class IPipelineManager;
	class ISamplerManager;
	class ITextureManager;
	class IShaderManager;
	class ITransferManager;
	class IPresentationSystem;

	class IPipelineBuilder;


	class IRenderDevice
	{

	protected:

		std::string GPU_NAME;

		const RenderingAPI m_renderingAPI;

		std::unique_ptr<IBufferManager> m_bufferManager;
		std::unique_ptr<ITransferManager> m_transferManager;

		std::unique_ptr<IPipelineManager> m_pipelineManager;
		std::unique_ptr<ITextureManager> m_textureManager;
		std::unique_ptr<IShaderManager> m_shaderManager;


		std::unique_ptr<IPresentationSystem> m_presentationSystem;


	public:

		IRenderDevice(const RenderingAPI renderingAPI);

		virtual ~IRenderDevice() = default;


		IBufferManager& getBufferManager();// Expose to user


		ITextureManager& getTextureManager(); // Could hog GPU // Expose to user
		IShaderManager& getShaderManager();
		ITransferManager& getTransferManager();  // Could hog GPU // Expose to user
		IPipelineManager& getPipelineManager();


		//move command buffer to here RenderDevice
		IPresentationSystem& getPresentationSystem();  // Could hog GPU

	

		//Should be stateless
		//virtual void beginFrame(const uint32_t frameIndex) = 0;

		virtual void waitTillGPUIdle() = 0;

	
	};





}