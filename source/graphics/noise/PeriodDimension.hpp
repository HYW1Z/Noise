/**
 * \file
 * \author Rudy Castan
 * \date 2024 Spring
 * \par CS250 Computer Graphics II
 * \copyright DigiPen Institute of Technology
 */
#pragma once

namespace graphics::noise
{
    enum class PeriodDimension : int
    {
        _2     = 1 << 1,
        _4     = 1 << 2,
        _8     = 1 << 3,
        _16    = 1 << 4,
        _32    = 1 << 5,
        _64    = 1 << 6,
        _128   = 1 << 7,
        _256   = 1 << 8,
        _512   = 1 << 9,
        _1024  = 1 << 10,
        _2048  = 1 << 11,
        _4096  = 1 << 12,
        _8192  = 1 << 13,
        _16384 = 1 << 14,

    };

    [[nodiscard]] constexpr int period_dimension_mask(PeriodDimension period_dimension) noexcept
    {
        return static_cast<int>(period_dimension) - 1;
    }
}
