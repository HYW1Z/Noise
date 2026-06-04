/**
 * \file
 * \author Ginam Park
 * \date 2025 Spring
 * \par CS250 Computer Graphics II
 * \copyright DigiPen Institute of Technology
 */
#pragma once

#include "Fade.hpp"
#include "Interpolation.hpp"
#include "NoiseCoordinate.hpp"
#include "PeriodDimension.hpp"
#include "PermutationHash.hpp"

#include "util/Random.hpp"
#include <glm/vec3.hpp>
#include <span>
#include <vector>

namespace graphics::noise
{
    template <typename T>
    class [[nodiscard]] ValueNoise
    {
    public:
        explicit ValueNoise(PeriodDimension period = PeriodDimension::_256, SmoothMethod smooth_method = SmoothMethod::Quintic);

        [[nodiscard]] T Evaluate(float x) const noexcept;
        [[nodiscard]] T Evaluate(float x, float y) const noexcept;
        [[nodiscard]] T Evaluate(float x, float y, float z) const noexcept;

        [[nodiscard]] constexpr PeriodDimension GetPeriodDimension() const noexcept;
        void                                    SetPeriod(PeriodDimension period);

        [[nodiscard]] constexpr SmoothMethod GetSmoothing() const noexcept;
        constexpr void                       SetSmoothing(SmoothMethod smooth_method);

        [[nodiscard]] std::span<T> GetValues() noexcept;

    private:
        PermutationHash hash;
        std::vector<T>  values;
        PeriodDimension periodDimension = PeriodDimension::_256;
        SmoothMethod    smoothing       = SmoothMethod::Quintic;
    };

    template <typename T>
    ValueNoise<T>::ValueNoise(PeriodDimension period, SmoothMethod smooth_method)
        : hash(period), periodDimension(period), smoothing(smooth_method)
    {
        const auto size = static_cast<size_t>(period);
        values.resize(size);
        for (auto& v : values)
        {
            float r = util::random();
            v = T(glm::vec3(r), 1.0f);
        }
    }

    template <typename T>
    T ValueNoise<T>::Evaluate(float x) const noexcept
    {
        const auto coord = make_noise_coord(x);
        const auto s     = fade(coord.interpolant, smoothing);
        LinearValues<T> lv;
        lv.Left  = values[static_cast<size_t>(hash(coord.base))];
        lv.Right = values[static_cast<size_t>(hash(coord.next))];
        return linear_mix(lv, s);
    }

    template <typename T>
    T ValueNoise<T>::Evaluate(float x, float y) const noexcept
    {
        const auto xc       = make_noise_coord(x);
        const auto yc       = make_noise_coord(y);
        const auto [s, t]   = fade(xc.interpolant, yc.interpolant, smoothing);
        BiLinearValues<T> bv;
        bv.Bottom.Left  = values[static_cast<size_t>(hash(xc.base, yc.base))];
        bv.Bottom.Right = values[static_cast<size_t>(hash(xc.next, yc.base))];
        bv.Top.Left     = values[static_cast<size_t>(hash(xc.base, yc.next))];
        bv.Top.Right    = values[static_cast<size_t>(hash(xc.next, yc.next))];
        return bilinear_mix(bv, s, t);
    }

    template <typename T>
    T ValueNoise<T>::Evaluate(float x, float y, float z) const noexcept
    {
        const auto xc          = make_noise_coord(x);
        const auto yc          = make_noise_coord(y);
        const auto zc          = make_noise_coord(z);
        const auto [s, t, p]   = fade(xc.interpolant, yc.interpolant, zc.interpolant, smoothing);
        TriLinearValues<T> tv;
        tv.Near.Bottom.Left  = values[static_cast<size_t>(hash(xc.base, yc.base, zc.base))];
        tv.Near.Bottom.Right = values[static_cast<size_t>(hash(xc.next, yc.base, zc.base))];
        tv.Near.Top.Left     = values[static_cast<size_t>(hash(xc.base, yc.next, zc.base))];
        tv.Near.Top.Right    = values[static_cast<size_t>(hash(xc.next, yc.next, zc.base))];
        tv.Far.Bottom.Left   = values[static_cast<size_t>(hash(xc.base, yc.base, zc.next))];
        tv.Far.Bottom.Right  = values[static_cast<size_t>(hash(xc.next, yc.base, zc.next))];
        tv.Far.Top.Left      = values[static_cast<size_t>(hash(xc.base, yc.next, zc.next))];
        tv.Far.Top.Right     = values[static_cast<size_t>(hash(xc.next, yc.next, zc.next))];
        return trilinear_mix(tv, s, t, p);
    }

    template <typename T>
    constexpr PeriodDimension ValueNoise<T>::GetPeriodDimension() const noexcept
    {
        return periodDimension;
    }

    template <typename T>
    void ValueNoise<T>::SetPeriod(PeriodDimension period)
    {
        periodDimension    = period;
        hash               = PermutationHash(period);
        const auto new_size = static_cast<size_t>(period);
        if (new_size > values.size())
        {
            values.reserve(new_size);
            while (values.size() < new_size)
            {
                values.push_back(T(glm::vec3(util::random()), 1.0f));
            }
        }
        else
        {
            values.resize(new_size);
        }
    }

    template <typename T>
    constexpr SmoothMethod ValueNoise<T>::GetSmoothing() const noexcept
    {
        return smoothing;
    }

    template <typename T>
    constexpr void ValueNoise<T>::SetSmoothing(SmoothMethod smooth_method)
    {
        smoothing = smooth_method;
    }

    template <typename T>
    std::span<T> ValueNoise<T>::GetValues() noexcept
    {
        return std::span<T>{ values };
    }

}
