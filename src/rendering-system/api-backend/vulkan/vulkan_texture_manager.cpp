
#include <vk_mem_alloc.h>
#include <the-engine/rendering-system/types/resource.h>
#include <the-engine/rendering-system/types/texture.h>
#include <the-engine/rendering-system/api-backend/vulkan/vulkan_texture_manager.h>
#include <the-engine/rendering-system/api-backend/vulkan/utils/vulkan_type_convertors.h>
#include <the-engine/rendering-system/api-backend/vulkan/vulkan_render_device.h>
#include <the-engine/rendering-system/api-backend/vulkan/types/vulkan_profile_limits.h>
#include <the-engine/rendering-system/api-backend/vulkan/vulkan_transfer_manager.h>

namespace TheEngine::RenderingSystem::VulkanBackend
{

	VkImageAspectFlags toVkAspectFlags(const ResourceFormat format)
	{
		switch (format)
		{
			// Depth Only
		case ResourceFormat::D16_UNORM:
		case ResourceFormat::D32_FLOAT:
			return VK_IMAGE_ASPECT_DEPTH_BIT;

			//Depth + Stencil
		case ResourceFormat::D24_S8_UINT:
		case ResourceFormat::D32_S8_FLOAT:
			return VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT;


		case ResourceFormat::UNKNOWN:
		default:
			//assert(false && "Unknown ResourceFormat used to create texture ");
			return VK_IMAGE_ASPECT_COLOR_BIT;
		}
	}

	VkImageViewType toVkImageViewType(const TextureType type)
	{
		switch (type) 
		{
		case TextureType::TEXTURE_1D:       return VK_IMAGE_VIEW_TYPE_1D;
		case TextureType::TEXTURE_2D:       return VK_IMAGE_VIEW_TYPE_2D;
		case TextureType::TEXTURE_3D:       return VK_IMAGE_VIEW_TYPE_3D;
		case TextureType::TEXTURE_CUBE_MAP: return VK_IMAGE_VIEW_TYPE_CUBE;
		case TextureType::TEXTURE_2D_ARRAY: return VK_IMAGE_VIEW_TYPE_2D_ARRAY;
			// case TextureType::UNKNOWN:          return VK_IMAGE_VIEW_TYPE_2D; 
		default:
			assert(false && "Unknown TextureType used to create texture ");
			return VK_IMAGE_VIEW_TYPE_2D;
		}
	}



	void VulkanTextureManager::updateBindlessSlot(const uint64_t slotIndex, VkSampler sampler, VkImageView imageView)
	{


		VkDescriptorImageInfo imageInfo{};
		imageInfo.imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
		imageInfo.imageView = imageView;
		imageInfo.sampler = sampler;
	
		VkWriteDescriptorSet write{};
		write.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
		write.dstSet = m_vulkanRenderDevice.getVulkanDescriptorSetManager().getBindlessImageVkDescriptorSet();// m_bindlessImageVkDescriptorSet;
		write.dstBinding = 0;
		write.dstArrayElement = slotIndex;
		write.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
		write.descriptorCount = 1;
		write.pImageInfo = &imageInfo;
		vkUpdateDescriptorSets(m_vulkanRenderDevice.getVkDevice(), 1, &write, 0, nullptr);

	}




	VulkanTextureManager::VulkanTextureManager(VulkanRenderDevice& vulkanRenderDevice) :
		m_vulkanRenderDevice(vulkanRenderDevice),
		m_vulkanSamplerManager(vulkanRenderDevice)
	{


	}

	VulkanTextureManager::~VulkanTextureManager()
	{
		for (auto& vulkanTexture : m_vulkanTextures)
		{
			vkDestroyImageView(m_vulkanRenderDevice.getVkDevice(), vulkanTexture.vkImageView, nullptr);

			vmaDestroyImage(
				m_vulkanRenderDevice.getVmaAllocator(),
				vulkanTexture.vkImage,
				vulkanTexture.vmaAllocation);
	
		}

		m_vulkanTextures.freeAll();
		m_bindlessSlots.freeAll();
	}


	TextureHandle VulkanTextureManager::createTexture(const TextureCreateInfo& textureCreateInfo)
	{

		const TextureDescription& desc = textureCreateInfo.desc;


		VkImageCreateInfo imageInfo{};
		imageInfo.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
		imageInfo.imageType = (desc.type == TextureType::TEXTURE_3D) ? VK_IMAGE_TYPE_3D : VK_IMAGE_TYPE_2D;
		imageInfo.extent.width = desc.width;
		imageInfo.extent.height = desc.height;
		imageInfo.extent.depth = desc.depth;
		imageInfo.mipLevels = std::max(1u, desc.mipLevelCount);
		imageInfo.arrayLayers = std::max(1u, desc.arrayLayerCount);
		imageInfo.format = toVkFormat(desc.format);
		imageInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
		imageInfo.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;//toVkImageLayout(textureCreateInfo.initialLayout);//VK_IMAGE_LAYOUT_UNDEFINED;
		imageInfo.usage = toVkImageUsageFlags(desc.usageFlags);
		imageInfo.samples = toVkSampleCountFlagBits(desc.sampleCount);

		imageInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;//POINT OF HEADACHE IN DESIGN
		//imageInfo.sharingMode = VK_SHARING_MODE_CONCURRENT;
		imageInfo.pQueueFamilyIndices = nullptr;



		if (desc.type == TextureType::TEXTURE_CUBE_MAP)
		{
			imageInfo.flags = VK_IMAGE_CREATE_CUBE_COMPATIBLE_BIT;
		}


		VkImage vkImage;
		VmaAllocation allocation;

		VmaAllocationCreateInfo allocInfo{};
		allocInfo.usage = VMA_MEMORY_USAGE_AUTO;
	


		VkResult result = vmaCreateImage(
			m_vulkanRenderDevice.getVmaAllocator(),
			&imageInfo,
			&allocInfo,
			&vkImage,
			&allocation,
			nullptr
		);

		if (result != VK_SUCCESS)
		{
			assert(false && "Failed to allocate memory for image");
		}



		VkImageViewCreateInfo viewInfo{};
		viewInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
		viewInfo.image = vkImage;
		viewInfo.viewType = toVkImageViewType(desc.type);
		viewInfo.format = imageInfo.format;
		viewInfo.subresourceRange.aspectMask = toVkAspectFlags(desc.format);
		viewInfo.subresourceRange.baseMipLevel = 0;
		viewInfo.subresourceRange.levelCount = desc.mipLevelCount;
		viewInfo.subresourceRange.baseArrayLayer = 0;
		viewInfo.subresourceRange.layerCount = desc.arrayLayerCount;

		VkImageView imageView{};
		vkCreateImageView(m_vulkanRenderDevice.getVkDevice(), &viewInfo, nullptr, &imageView);


		VulkanTexture vulkanTexture{};

		vulkanTexture.createinfo = textureCreateInfo;
		vulkanTexture.vkImage = vkImage;
		vulkanTexture.vkImageView = imageView;
		vulkanTexture.vmaAllocation = allocation;





	


		if (textureCreateInfo.makeBindless)
		{
			uint64_t bindlessHandle = m_bindlessSlots.addItem(true);

			assert(textureCreateInfo.useSampler && "Bindless selected But no Sampler Options");

			VkSampler vkSampler = m_vulkanSamplerManager.getVkSampler(textureCreateInfo.samplerCreateInfo);
			updateBindlessSlot(bindlessHandle, vkSampler, imageView);

			vulkanTexture.bindlessSlotIndex = bindlessHandle;
		}


		TextureHandle textureHandle{};
		textureHandle.id = m_vulkanTextures.addItem(vulkanTexture);

		return textureHandle;
	}



	TextureHandle VulkanTextureManager::createTexture(const TextureCreateInfo& textureCreateInfo, const std::byte* data, const size_t size)
	{

		const auto textureHandle = createTexture(textureCreateInfo);

		auto vulkanTexture = getVulkanTexture(textureHandle);

		m_vulkanRenderDevice.getTransferManager().upload(data,size, textureHandle);

		return textureHandle;
	}


	uint64_t VulkanTextureManager::getBindlessSlotIndex(TextureHandle textureHandle)
	{
		const auto& VulkanTexture = m_vulkanTextures.get(textureHandle.id);
		assert(VulkanTexture.createinfo.makeBindless && "Trying to get Bindless Slot Index for non Bindless created texture");

		return VulkanTexture.bindlessSlotIndex;
	}

	void VulkanTextureManager::destroyTexture(TextureHandle textureHandle)
	{
		const auto& vulkanTexture = m_vulkanTextures.get(textureHandle.id);
		
		if (vulkanTexture.createinfo.makeBindless)
		{
			m_bindlessSlots.remove(vulkanTexture.bindlessSlotIndex);
		}

		vmaDestroyImage(
			m_vulkanRenderDevice.getVmaAllocator(),
			vulkanTexture.vkImage,
			vulkanTexture.vmaAllocation);
		
		m_vulkanTextures.remove(textureHandle.id);
	}



	VulkanTexture VulkanTextureManager::getVulkanTexture(TextureHandle textureHandle)
	{
		return m_vulkanTextures.get(textureHandle.id);
	}


}