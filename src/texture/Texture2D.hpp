#pragma once

#include <filesystem>

#include <cglm/struct/ivec2.h>


class Texture2D final
{
public:
    Texture2D() noexcept;
    ~Texture2D() noexcept;

    bool loadFromFile(const std::filesystem::path& filepath, VkCommandPool pool) noexcept;
    void destroy() noexcept;

    VkImageView getImageView() const noexcept;
    VkSampler   getSampler() const noexcept;
    ivec2s      getSize() const noexcept;

private:
    bool createSampler() noexcept;

    VkDeviceMemory m_imageMemory = nullptr;
    VkImage        m_image       = nullptr;
    VkImageView    m_imageView   = nullptr;
    VkSampler      m_sampler     = nullptr;
    ivec2s         m_size{0, 0};
};