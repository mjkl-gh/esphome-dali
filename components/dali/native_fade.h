#pragma once

#include <cmath>
#include <cstdint>

namespace esphome {
namespace dali {

struct NativeFadeTime {
    uint8_t code;
    uint32_t milliseconds;
};

inline NativeFadeTime nearest_native_fade_time(uint32_t requested_ms) {
    NativeFadeTime best{1, 707};
    float best_error = INFINITY;
    for (uint8_t code = 1; code <= 15; code++) {
        float duration = 500.0f * sqrtf(static_cast<float>(1U << code));
        float error = fabsf(duration - static_cast<float>(requested_ms));
        if (error < best_error) {
            best_error = error;
            best = {code, static_cast<uint32_t>(roundf(duration))};
        }
    }
    return best;
}

}  // namespace dali
}  // namespace esphome
