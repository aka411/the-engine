#pragma once


namespace TheEngine::RenderingSystem::VulkanBackend
{



	struct VulkanImageBarrier
	{
		VkPipelineStageFlags2 stageMask;
		VkAccessFlags2 accessMask;
		VkImageLayout layout;
	};
	const VulkanImageBarrier getBarrier(const TextureLayout textureLayout)
	{



		VulkanImageBarrier vulkanImageBarrier{};

		switch (textureLayout)
		{
		case TextureLayout::COLOR_ATTACHMENT:
		{

			vulkanImageBarrier.stageMask = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT;
			vulkanImageBarrier.accessMask = VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT;
			vulkanImageBarrier.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
			break;
		}


		case TextureLayout::SHADER_READ_ONLY:
		{
			vulkanImageBarrier.stageMask = VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;//COMPUTE????
			vulkanImageBarrier.accessMask = VK_ACCESS_2_SHADER_READ_BIT;
			vulkanImageBarrier.layout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;

			break;
		}
		case TextureLayout::GENERAL :
		{
			//static_assert(false && "DEAL WITH THIS");
			assert(false && "DEAL WITH THIS");
			/*
			//Implicitly signal compute
			vulkanImageBarrier.stageMask = ;//COMPUTE????
			vulkanImageBarrier.accessMask = ;
			vulkanImageBarrier.layout = ;
			*/
			break;
		}
		case TextureLayout::PRESENT_SRC:
		{
			vulkanImageBarrier.stageMask = VK_PIPELINE_STAGE_2_NONE; //VK_PIPELINE_STAGE_2_BOTTOM_OF_PIPE_BIT;
			vulkanImageBarrier.accessMask = VK_ACCESS_2_NONE;
			vulkanImageBarrier.layout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;

			break;
		}
		case TextureLayout::UNDEFINED:
		{
			vulkanImageBarrier.stageMask = VK_PIPELINE_STAGE_2_NONE;
			//VK_PIPELINE_STAGE_2_TOP_OF_PIPE_BIT,
			vulkanImageBarrier.accessMask = VK_ACCESS_2_NONE;
			vulkanImageBarrier.layout = VK_IMAGE_LAYOUT_UNDEFINED;
			break;
		}
		case TextureLayout::TRANSFER_DST:
		{
			vulkanImageBarrier.stageMask = VK_PIPELINE_STAGE_2_NONE; 
			vulkanImageBarrier.accessMask = VK_ACCESS_2_NONE;
			vulkanImageBarrier.layout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
			break;
		}

		case TextureLayout::DEPTH_STENCIL:
		{
			//TODO : Need to check this

			//assert(false);
			//VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT;

			// We need to both read (for testing) and write (for updating) depth
			//VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_READ_BIT | VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT,


				//VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
			break;
		}

		default:
		{

			assert(false && "Unknwon Layout");
		}
		}
		return vulkanImageBarrier;
	}




	bool isDepthFormat(ResourceFormat format)
	{
		switch (format)
		{
		case ResourceFormat::D16_UNORM:
		case ResourceFormat::D32_FLOAT:
		case ResourceFormat::D24_S8_UINT:
		case ResourceFormat::D32_S8_FLOAT:
			return true;
		default:
			return false;
		}
	}



	bool hasStencilComponent(ResourceFormat format)
	{
		switch (format)
		{
		case ResourceFormat::D24_S8_UINT:
		case ResourceFormat::D32_S8_FLOAT:
			return true;
		default:
			return false;
		}
	}








	//TRANSITION HELPERS




	void insertBarrierFromShaderWriteToShaderRead(VkCommandBuffer& vkCommandBuffer, VkImage vkImage)
	{
		//Write To Read

		VkImageMemoryBarrier2 imageBarrier{};
		imageBarrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2;
		imageBarrier.pNext = nullptr;


		imageBarrier.srcStageMask = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT;
		imageBarrier.srcAccessMask = VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT;



		imageBarrier.dstStageMask = VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;;
		imageBarrier.dstAccessMask = VK_ACCESS_2_SHADER_READ_BIT;


		imageBarrier.oldLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
		imageBarrier.newLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;

		imageBarrier.image = vkImage;
		imageBarrier.subresourceRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 };


		VkDependencyInfo dependencyInfo{};
		dependencyInfo.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO;
		dependencyInfo.imageMemoryBarrierCount = 1;
		dependencyInfo.pImageMemoryBarriers = &imageBarrier;


		vkCmdPipelineBarrier2(vkCommandBuffer, &dependencyInfo);


	}



	void insertBarrierFromShaderReadToShaderWrite(VkCommandBuffer& vkCommandBuffer, VkImage vkImage)
	{

		//Read To Write

		VkImageMemoryBarrier2 imageBarrier{};
		imageBarrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2;


		imageBarrier.srcStageMask = VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
		imageBarrier.srcAccessMask = VK_ACCESS_2_SHADER_READ_BIT;


		imageBarrier.dstStageMask = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT;
		imageBarrier.dstAccessMask = VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT;


		imageBarrier.oldLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
		imageBarrier.newLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

		imageBarrier.image = vkImage;
		imageBarrier.subresourceRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 };

		VkDependencyInfo dependencyInfo{};
		dependencyInfo.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO;
		dependencyInfo.imageMemoryBarrierCount = 1;
		dependencyInfo.pImageMemoryBarriers = &imageBarrier;

		vkCmdPipelineBarrier2(vkCommandBuffer, &dependencyInfo);
	}



	/////////////////////////////////////////




	void prepareImageForDrawing(VkCommandBuffer cmd, VkImage image)
	{
		VkImageMemoryBarrier2 barrier{};
		barrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2;


		barrier.oldLayout = VK_IMAGE_LAYOUT_UNDEFINED;
		barrier.newLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

		barrier.srcStageMask = VK_PIPELINE_STAGE_2_NONE;
		barrier.srcAccessMask = 0;

		barrier.dstStageMask = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT;
		barrier.dstAccessMask = VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT;

		barrier.image = image;
		barrier.subresourceRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 };

		VkDependencyInfo dep{};
		dep.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO;
		dep.imageMemoryBarrierCount = 1;
		dep.pImageMemoryBarriers = &barrier;

		vkCmdPipelineBarrier2(cmd, &dep);
	}




	void prepareImageForPresent(VkCommandBuffer cmd, VkImage image)
	{
		VkImageMemoryBarrier2 barrier{};
		barrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2;

		barrier.oldLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
		barrier.newLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;

		barrier.srcStageMask = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT;
		barrier.srcAccessMask = VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT;


		barrier.dstStageMask = VK_PIPELINE_STAGE_2_BOTTOM_OF_PIPE_BIT;
		barrier.dstAccessMask = 0;

		barrier.image = image;
		barrier.subresourceRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 };

		VkDependencyInfo dep{};
		dep.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO;
		dep.imageMemoryBarrierCount = 1;
		dep.pImageMemoryBarriers = &barrier;

		vkCmdPipelineBarrier2(cmd, &dep);
	}

}
