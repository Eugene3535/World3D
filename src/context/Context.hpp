#pragma once

#include <type_traits>

#include "context/device/VulkanDevice.hpp"
#include "context/gpu/VulkanPhysicalDevice.hpp"
#include "context/instance/VulkanInstance.hpp"
#include "context/allocator/VulkanAllocator.hpp"


class VulkanContext final
{
public:
    VulkanContext() noexcept;

    bool create() noexcept;
    void destroy() noexcept;

    template <class T>
    const T* get() const noexcept
    {
        if constexpr (std::is_same_v<T, VulkanInstance>)
            return &m_instance;
        else if constexpr (std::is_same_v<T, VulkanPhysicalDevice>)
            return &m_physicalDevice;
        else if constexpr (std::is_same_v<T, VulkanDevice>)
            return &m_logicalDevice;
        else if constexpr (std::is_same_v<T, VulkanAllocator>)
            return &m_allocator;

        return nullptr;
    }

    static VulkanContext* getContext() noexcept;

private:
    VulkanInstance       m_instance;
    VulkanPhysicalDevice m_physicalDevice;
    VulkanDevice         m_logicalDevice;
    VulkanAllocator m_allocator;
};

#define vkContext VulkanContext::getContext()