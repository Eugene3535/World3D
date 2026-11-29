#pragma once

#include <array>

#include "utils/Tools.hpp"


struct SyncManager
{
    bool create() noexcept;
    void destroy() noexcept;

    std::array<VkSemaphore, MaxFramesInFlight> imageAvailableSemaphores = {nullptr, nullptr};
    std::array<VkSemaphore, MaxFramesInFlight> renderFinishedSemaphores = {nullptr, nullptr};
    std::array<VkFence, MaxFramesInFlight>     inFlightFences           = {nullptr, nullptr};
    uint32_t                                   currentFrame             = 0;
};