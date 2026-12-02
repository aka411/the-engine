#pragma once
#include <the-engine/rendering-system/rhi/i_texture_manager.h>
#include <the-engine/rendering-system/api-backend/vulkan/vulkan_sampler_manager.h>
#include <the-engine/rendering-system/types/rendering_system_handles.h>
#include <the-engine/rendering-system/types/texture.h>
#include <the-engine/rendering-system/api-backend/vulkan/types/texture.h>

#include <vector>

namespace TheEngine::RenderingSystem::VulkanBackend
{


	class VulkanTransferManager;
	class VulkanTextureManager final : public ITextureManager
	{

	private:

		VulkanRenderDevice& m_vulkanRenderDevice;

		VkDescriptorPool m_bindlessImageVkDescriptorPool{};
		VkDescriptorSet m_bindlessImageVkDescriptorSet{};


		VulkanSamplerManager m_vulkanSamplerManager;
		VulkanTransferManager* m_vulkanTransferManager{ nullptr };

		std::vector<VulkanTexture> m_vulkanTextures;


		void updateBindlessSlot(const uint64_t slotIndex, VkSampler sampler, VkImageView imageView);
		size_t storeVulkanTexture(const VulkanTexture vulkanTexture);


	public:


		VulkanTextureManager(VulkanRenderDevice& vulkanRenderDevice);

		~VulkanTextureManager();


		TextureHandle createTexture(const TextureCreateInfo& textureCreateInfo) override;
		//TextureHandle createTexture(const TextureCreateInfo& textureCreateInfo, TheEngine::Memory::MemoryBlock&& initialData) override;
		TextureHandle createTexture(const TextureCreateInfo& textureCreateInfo,const std::byte* data, const size_t size) override;
		void destroyTexture(const TextureHandle& textureHandle) override;


		/*NATIVE METHODS*/
		//VkDescriptorSet getBindlessImageVkDescriptorSet();
		VulkanTexture getVulkanTexture(const TextureHandle& textureHandle);
	};



}