#include <cstring>

#include "context/Context.hpp"
#include "files/StbImage.hpp"
#include "texture/Texture2D.hpp"
#include "utils/Tools.hpp"


template <class T>
static void DestroyResource(VkDevice device, T& resource, void (*pfnDestroy)(VkDevice, T, const VkAllocationCallbacks*)) noexcept
{
    if (resource)
    {
        pfnDestroy(device, resource, VK_NULL_HANDLE);
        resource = VK_NULL_HANDLE;
    }
}


struct BufferMemoryDeleter
{
    ~BufferMemoryDeleter()
    {
        const auto device = vkContext->get<VulkanDevice>()->getHandle();

        DestroyResource<VkBuffer>(device, buffer, vkDestroyBuffer);
        DestroyResource<VkDeviceMemory>(device, memory, vkFreeMemory);
    }

    VkDeviceMemory memory = nullptr;
    VkBuffer       buffer = nullptr;
};


Texture2D::Texture2D() noexcept  = default;
Texture2D::~Texture2D() noexcept = default;


bool Texture2D::loadFromFile(const std::filesystem::path& filepath, VkCommandPool pool) noexcept
{
    destroy();

    const auto physicalDevice = vkContext->get<VulkanPhysicalDevice>()->getHandle();
    const auto logicalDevice  = vkContext->get<VulkanDevice>()->getHandle();

    StbImage stbImage;

    if (!stbImage.loadFromFile(filepath, StbImage::Alpha))
        return false;

    m_size                 = {stbImage.width, stbImage.height};
    VkDeviceSize imageSize = stbImage.width * stbImage.height * 4;

    VkDeviceMemory stagingBufferMemory;
    VkBuffer stagingBuffer = vktools::CreateBuffer(imageSize,
                                                   VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
                                                   VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
                                                   &stagingBufferMemory,
                                                   logicalDevice,
                                                   physicalDevice);

    if (!stagingBuffer)
        return false;

    BufferMemoryDeleter guard = {stagingBufferMemory, stagingBuffer};

    if (void* data; vkMapMemory(logicalDevice, stagingBufferMemory, 0, imageSize, 0, &data) == VK_SUCCESS)
    {
        memcpy(data, stbImage.pixels.get(), static_cast<size_t>(imageSize));
        vkUnmapMemory(logicalDevice, stagingBufferMemory);
    }
    else
        return false;

    const VkExtent2D extent = {static_cast<uint32_t>(stbImage.width), static_cast<uint32_t>(stbImage.height)};

    if (m_image = vktools::CreateImage2D(extent,
                                         VK_FORMAT_R8G8B8A8_SRGB,
                                         VK_IMAGE_TILING_OPTIMAL,
                                         VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_SAMPLED_BIT,
                                         VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
                                         &m_imageMemory);
        !m_image)
        return false;

    if (!vktools::TransitionImageLayout(m_image,
                                        VK_FORMAT_R8G8B8A8_SRGB,
                                        VK_IMAGE_LAYOUT_UNDEFINED,
                                        VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                                        pool))
        return false;

    if (!vktools::CopyBufferToImage(stagingBuffer,
                                    m_image,
                                    static_cast<uint32_t>(stbImage.width),
                                    static_cast<uint32_t>(stbImage.height),
                                    pool))
        return false;

    if (!vktools::TransitionImageLayout(m_image,
                                        VK_FORMAT_R8G8B8A8_SRGB,
                                        VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                                        VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
                                        pool))
        return false;

    if (m_imageView = vktools::CreateImageView2D(m_image, VK_FORMAT_R8G8B8A8_SRGB, VK_IMAGE_ASPECT_COLOR_BIT); !m_imageView)
        return false;

    if (!createSampler())
        return false;

    return true;
}


void Texture2D::destroy() noexcept
{
    const auto device = vkContext->get<VulkanDevice>()->getHandle();

    DestroyResource<VkSampler>(device, m_sampler, vkDestroySampler);
    DestroyResource<VkImageView>(device, m_imageView, vkDestroyImageView);
    DestroyResource<VkImage>(device, m_image, vkDestroyImage);
    DestroyResource<VkDeviceMemory>(device, m_imageMemory, vkFreeMemory);
}


VkImageView Texture2D::getImageView() const noexcept
{
    return m_imageView;
}


VkSampler Texture2D::getSampler() const noexcept
{
    return m_sampler;
}


ivec2s Texture2D::getSize() const noexcept
{
    return m_size;
}


bool Texture2D::createSampler() noexcept
{
    const auto physicalDevice = vkContext->get<VulkanPhysicalDevice>()->getHandle();
    const auto device         = vkContext->get<VulkanDevice>()->getHandle();

    VkPhysicalDeviceProperties properties;
    vkGetPhysicalDeviceProperties(physicalDevice, &properties);

    const VkSamplerCreateInfo samplerInfo =
        {.sType                   = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO,
         .pNext                   = nullptr,
         .flags                   = 0,
         .magFilter               = VK_FILTER_LINEAR,
         .minFilter               = VK_FILTER_LINEAR,
         .mipmapMode              = VK_SAMPLER_MIPMAP_MODE_LINEAR,
         .addressModeU            = VK_SAMPLER_ADDRESS_MODE_REPEAT,
         .addressModeV            = VK_SAMPLER_ADDRESS_MODE_REPEAT,
         .addressModeW            = VK_SAMPLER_ADDRESS_MODE_REPEAT,
         .mipLodBias              = 0.f,
         .anisotropyEnable        = VK_TRUE,
         .maxAnisotropy           = properties.limits.maxSamplerAnisotropy,
         .compareEnable           = VK_FALSE,
         .compareOp               = VK_COMPARE_OP_ALWAYS,
         .minLod                  = 0.f,
         .maxLod                  = 0.f,
         .borderColor             = VK_BORDER_COLOR_INT_OPAQUE_BLACK,
         .unnormalizedCoordinates = VK_FALSE};

    return (vkCreateSampler(device, &samplerInfo, nullptr, &m_sampler) == VK_SUCCESS);
}