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
    enum class SmoothMethod
    {
        Linear,
        Cosine,
        Smoothstep,
        Quintic
    };

    inline auto fade(float x, SmoothMethod smoothing) noexcept
    {
        switch (smoothing)
        {
            case SmoothMethod::Cosine: return (1.0f - std::cos(x * 3.1415926535897932f)) * 0.5f;
            case SmoothMethod::Smoothstep: return x * x * (3.0f - 2.0f * x);
            case SmoothMethod::Quintic: return x * x * x * (x * (x * 6.0f - 15.0f) + 10.0f);
            case SmoothMethod::Linear:
            default: return x;
        }
    }

    inline auto fade(float x, float y, SmoothMethod smoothing) noexcept
    {
        struct Result
        {
            float s;
            float t;
        };
        return Result{ fade(x, smoothing), fade(y, smoothing) };
    }

    inline auto fade(float x, float y, float z, SmoothMethod smoothing) noexcept
    {
        struct Result
        {
            float s;
            float t;
            float p;
        };
        return Result{ fade(x, smoothing), fade(y, smoothing), fade(z, smoothing) };
    }
}
