#pragma once

#include <array>

#include "utils/Tools.hpp"


struct CommandBufferPool
{
    bool create() noexcept;
    void destroy() noexcept;

    VkCommandPool                                  handle         = nullptr;
    std::array<VkCommandBuffer, MaxFramesInFlight> commandBuffers = {nullptr, nullptr};
};