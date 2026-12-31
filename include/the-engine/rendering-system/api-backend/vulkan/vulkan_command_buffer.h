#pragma once
#include <volk.h>
#include <the-engine/rendering-system/rhi/i_command_buffer.h>
#include <the-engine/rendering-system/types/texture.h>
#include <the-engine/rendering-system/api-backend/vulkan/types/pipeline.h>




namespace TheEngine::RenderingSystem::VulkanBackend
{


	class VulkanRenderDevice;
	class VulkanCommandBuffer final : public ICommandBuffer
	{

	private:

		VulkanRenderDevice& m_vulkanRenderDevice;

		uint32_t m_vulkanQueueFamilyIndex{ 0 };
		VkQueue m_vulkanTargetQueue{ VK_NULL_HANDLE };
		VkCommandBuffer m_vkCommandBuffer{ VK_NULL_HANDLE };


		VulkanPipelineObject m_vulkanPipelineObject{};


		VulkanCommandBuffer(const VulkanCommandBuffer&) = delete;
		VulkanCommandBuffer& operator=(const VulkanCommandBuffer&) = delete;

	public:


		VulkanCommandBuffer(VulkanRenderDevice& vulkanRenderDevice, VkCommandBuffer vkCommandBuffer, uint32_t vulkanQueueFamilyIndex,
		VkQueue vulkanTargetQueue);

		~VulkanCommandBuffer() override;



		VulkanCommandBuffer(VulkanCommandBuffer&&) noexcept = default;
		VulkanCommandBuffer& operator=(VulkanCommandBuffer&&) noexcept = default;



		// Recording Control
		 void beginCommandBuffer() override;

		 void beginRendering(const Framebuffer& framebuffer) override;
		 void endRendering() override;

		 void endCommandBuffer() override;//end Recording



		 void reset() override;


		// Pipeline & State
		 void bindPipeline(const PipelineHandle& pipelineHandle) override;
		 void setViewPort(float x, float y, float width, float height) override;
		 void setScissor(const int32_t x, const int32_t y, const uint32_t width, const uint32_t height) override;



		// Resource Binding
		 void bindBindlessDescriptorSet() override;
		 void bindUniformBuffer(uint32_t set, uint32_t binding, const BufferHandle& bufferHandle, uint64_t offset, uint64_t range) override;
		 void bindStorageBuffer(uint32_t set, uint32_t binding, const BufferHandle& bufferHandle, uint64_t offset, uint64_t range) override;

		 void bindVertexBuffer(int bindingPoint, const BufferHandle& bufferHandle) override;
		 void bindIndexBuffer(const BufferHandle& bufferHandle) override;


		 void setPushConstants(const void* data, uint32_t size) override;


		// Barriers
		 void insertImageBarrier(const TextureHandle texturehandle, const TextureLayout srcLayout, const TextureLayout dstLayout) override;
		 void insertImageBarrierForSwapChainImage(const TextureLayout srcLayout, const TextureLayout dstLayout) override;

		 //Vulkan Method
		 void insertImageBarrier(VkImage vkImage, VkImageView vkImageView, const TextureLayout srcLayout, const TextureLayout dstLayout);




		//Draw Commands
		 void drawIndexed(uint32_t indexCount, uint32_t firstIndex, int32_t vertexOffset) override;
		 void draw(uint32_t vertexCount, uint32_t firstVertex) override;





		//Native Methods

		VkCommandBuffer& getVkCommandBuffer();

		uint32_t getVulkanQueueFamilyIndex() const;
		VkQueue getVulkanTargetQueue() const;

	};






}

