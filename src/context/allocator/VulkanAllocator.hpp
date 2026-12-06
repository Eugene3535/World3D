#pragma once

#include <vma/vk_mem_alloc.h>

#include "utils/VulkanHandle.hpp"


class VulkanAllocator : 
    public VulkanHandle<VmaAllocator>
{
public:
    VulkanAllocator() noexcept;
    ~VulkanAllocator();

    bool create(VkInstance instance, VkPhysicalDevice physicalDevice, VkDevice device) noexcept;
    void destroy() noexcept;
};