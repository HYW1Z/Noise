/**
 * \file
 * \author Ginam Park
 * \date 2025 Spring
 * \par CS250 Computer Graphics II
 * \copyright DigiPen Institute of Technology
 */
#pragma once

#include <cmath>

namespace graphics::noise
{
    struct [[nodiscard]] NoiseCoordinate
    {
        int   base        = 0;
        int   next        = 0;
        float interpolant = 0.0f;
    };

    inline NoiseCoordinate make_noise_coord(float input) noexcept
    {
        int   base        = static_cast<int>(std::floor(input));
        float interpolant = input - static_cast<float>(base);
        return { base, base + 1, interpolant };
    }

}
