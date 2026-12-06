#include "context/allocator/VulkanAllocator.hpp"


VulkanAllocator::VulkanAllocator() noexcept = default;
VulkanAllocator::~VulkanAllocator() = default;


bool VulkanAllocator::create(VkInstance instance, VkPhysicalDevice physicalDevice, VkDevice device) noexcept
{
    destroy();

    const VmaVulkanFunctions vkFunctions =
    {   
        .vkGetInstanceProcAddr = vkGetInstanceProcAddr, 
        .vkGetDeviceProcAddr = vkGetDeviceProcAddr, 
        .vkCreateImage = vkCreateImage
    };

    const VmaAllocatorCreateInfo allocatorCI = 
    {   
        .flags = VMA_ALLOCATOR_CREATE_BUFFER_DEVICE_ADDRESS_BIT, 
        .physicalDevice = physicalDevice, 
        .device = device, 
        .pVulkanFunctions = &vkFunctions, 
        .instance = instance
    };

    return vmaCreateAllocator(&allocatorCI, &m_handle) == VK_SUCCESS;
}


void VulkanAllocator::destroy() noexcept
{
    if (m_handle)
    {
        vmaDestroyAllocator(m_handle);
        m_handle = VK_NULL_HANDLE;
    }
}