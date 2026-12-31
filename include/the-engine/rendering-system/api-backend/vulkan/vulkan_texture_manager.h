#pragma once
#include <the-engine/rendering-system/rhi/i_texture_manager.h>
#include <the-engine/rendering-system/api-backend/vulkan/vulkan_sampler_manager.h>
#include <the-engine/rendering-system/types/rendering_system_handles.h>
#include <the-engine/rendering-system/types/texture.h>
#include <the-engine/rendering-system/api-backend/vulkan/types/texture.h>

#include <the-engine/utils/slot_vector.h>

namespace TheEngine::RenderingSystem::VulkanBackend
{


	class VulkanTransferManager;
	class VulkanTextureManager final : public ITextureManager
	{

	private:

		VulkanRenderDevice& m_vulkanRenderDevice;

		//VkDescriptorPool m_bindlessImageVkDescriptorPool{};
		//VkDescriptorSet m_bindlessImageVkDescriptorSet{};

		VulkanSamplerManager m_vulkanSamplerManager;

		SlotVector<VulkanTexture> m_vulkanTextures;
		SlotVector<bool> m_bindlessSlots;

		void updateBindlessSlot(const uint64_t slotIndex, VkSampler sampler, VkImageView imageView);

	public:


		VulkanTextureManager(VulkanRenderDevice& vulkanRenderDevice);

		~VulkanTextureManager();


		TextureHandle createTexture(const TextureCreateInfo& textureCreateInfo) override;
		TextureHandle createTexture(const TextureCreateInfo& textureCreateInfo,const std::byte* data, const size_t size) override;
		uint64_t getBindlessSlotIndex(TextureHandle textureHandle) override;

		void destroyTexture(TextureHandle textureHandle) override;


		/*NATIVE METHODS*/
		//VkDescriptorSet getBindlessImageVkDescriptorSet();
		VulkanTexture getVulkanTexture(TextureHandle textureHandle);
	};



}