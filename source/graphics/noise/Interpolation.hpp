/**
 * \file
 * \author Ginam Park
 * \date 2025 Spring
 * \par CS250 Computer Graphics II
 * \copyright DigiPen Institute of Technology
 */
#pragma once

namespace graphics::noise
{

    template <typename T>
    struct LinearValues
    {
        T Left{};
        T Right{};
    };

    template <typename T, typename U>
    constexpr auto linear_mix(const LinearValues<T>& values, U s) noexcept
    {
        return values.Left * (U(1) - s) + values.Right * s;
    }

    template <typename T>
    struct BiLinearValues
    {
        LinearValues<T> Bottom{};
        LinearValues<T> Top{};
    };

    template <typename T, typename U>
    constexpr auto bilinear_mix(const BiLinearValues<T>& values, U s, U t) noexcept
    {
        auto bottom = linear_mix(values.Bottom, s);
        auto top    = linear_mix(values.Top, s);
        return bottom * (U(1) - t) + top * t;
    }

    template <typename T>
    struct TriLinearValues
    {
        BiLinearValues<T> Near{};
        BiLinearValues<T> Far{};
    };

    template <typename T, typename U>
    constexpr auto trilinear_mix(const TriLinearValues<T>& values, U s, U t, U p) noexcept
    {
        auto near_val = bilinear_mix(values.Near, s, t);
        auto far_val  = bilinear_mix(values.Far, s, t);
        return near_val * (U(1) - p) + far_val * p;
    }
}
