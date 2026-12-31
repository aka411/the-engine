#include <the-engine/rendering-system/api-backend/vulkan/vulkan_sampler_manager.h>
#include <the-engine/rendering-system/api-backend/vulkan/vulkan_render_device.h>

namespace TheEngine::RenderingSystem::VulkanBackend
{


	VulkanSamplerManager::VulkanSamplerManager(VulkanRenderDevice& vulkanRenderDevice) :
		m_vulkanRenderDevice(vulkanRenderDevice)
	{

	}

	VulkanSamplerManager::~VulkanSamplerManager()
	{
		for (auto& vkSampler : m_cachedVulkanSamplers)
		{
			vkDestroySampler(
				m_vulkanRenderDevice.getVkDevice(),
				vkSampler.second,
				nullptr);
		}
	}

	VkSampler VulkanSamplerManager::getVkSampler(const SamplerCreateInfo& samplerCreateInfo)
	{

		if (m_cachedVulkanSamplers.find(samplerCreateInfo) == m_cachedVulkanSamplers.end())
		{
			//TODO
			VkSamplerCreateInfo samplerInfo{};
			samplerInfo.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;

			// Filtering settings
			samplerInfo.magFilter = VK_FILTER_LINEAR;
			samplerInfo.minFilter = VK_FILTER_LINEAR;

			// Wrapping (Address mode)
			samplerInfo.addressModeU = VK_SAMPLER_ADDRESS_MODE_REPEAT;
			samplerInfo.addressModeV = VK_SAMPLER_ADDRESS_MODE_REPEAT;
			samplerInfo.addressModeW = VK_SAMPLER_ADDRESS_MODE_REPEAT;

			// Anisotropic Filtering
			// This needs more work 
			//samplerInfo.anisotropyEnable = VK_TRUE;
			//samplerInfo.maxAnisotropy = 16.0f; // NOTE : Need to check limits via VkPhysicalDeviceProperties

			// Border and LOD
			samplerInfo.borderColor = VK_BORDER_COLOR_INT_OPAQUE_BLACK;
			samplerInfo.unnormalizedCoordinates = VK_FALSE; // Use [0, 1] range
			samplerInfo.compareEnable = VK_FALSE;
			samplerInfo.mipmapMode = VK_SAMPLER_MIPMAP_MODE_LINEAR;
			samplerInfo.minLod = 0.0f;
			samplerInfo.maxLod = VK_LOD_CLAMP_NONE;


			VkSampler textureSampler;
			if (vkCreateSampler(m_vulkanRenderDevice.getVkDevice(), &samplerInfo, nullptr, &textureSampler) != VK_SUCCESS)
			{
				throw std::runtime_error("failed to create texture sampler!");
			}


			m_cachedVulkanSamplers[samplerCreateInfo] = textureSampler;
		}

		return m_cachedVulkanSamplers.at(samplerCreateInfo);
	}





}