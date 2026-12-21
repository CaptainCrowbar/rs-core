#pragma once

#include "rs-core/log.hpp"
#include <algorithm>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iterator>
#include <limits>
#include <print>
#include <ranges>
#include <string_view>
#include <type_traits>

namespace RS {

    // Sanity check

    static_assert(std::numeric_limits<unsigned char>::digits == 8);
    static_assert(sizeof(int) >= 4);

    // Primitive concepts

    template <typename T>
    concept ByteType = std::same_as<T, char>
        || std::same_as<T, unsigned char>
        || std::same_as<T, std::byte>;

    template <typename T>
    concept Character = std::same_as<T, char>
        || std::same_as<T, char8_t>
        || std::same_as<T, char16_t>
        || std::same_as<T, char32_t>
        || std::same_as<T, wchar_t>;

    template <typename T> struct MetaMutableReference: std::false_type {};
    template <typename T> struct MetaMutableReference<T&>: std::true_type {};
    template <typename T> struct MetaMutableReference<const T&>: std::false_type {};
    template <typename T> concept Reference = std::is_reference_v<T>;
    template <typename T> concept MutableReference = MetaMutableReference<T>::value;
    template <typename T> concept ConstReference = Reference<T> && ! MutableReference<T>;
    template <typename T> concept NonReference = ! std::is_reference_v<T>;

    // Arithmetic concepts

    template <typename T>
    concept Arithmetic = std::numeric_limits<T>::is_specialized
        && ! std::same_as<T, bool>
        && ! Character<T>;

    template <typename T>
    concept FixedPointArithmetic = Arithmetic<T>
        && std::numeric_limits<T>::is_fixed_point;

    template <typename T>
    concept RationalArithmetic = Arithmetic<T>
        && std::numeric_limits<T>::is_rational;

    template <typename T>
    concept FloatingPoint = Arithmetic<T>
        && ! FixedPointArithmetic<T>
        && ! RationalArithmetic<T>
        && ! std::numeric_limits<T>::is_integer;

    template <typename T>
    concept Integral = Arithmetic<T>
        && ! FixedPointArithmetic<T>
        && ! RationalArithmetic<T>
        && std::numeric_limits<T>::is_integer;

    template <typename T>
    concept SignedIntegral = Integral<T>
        && std::numeric_limits<T>::is_signed;

    template <typename T>
    concept UnsignedIntegral = Integral<T>
        && ! std::numeric_limits<T>::is_signed;

    template <typename T>
    concept NonIntegralArithmetic = Arithmetic<T>
        && ! Integral<T>;

    // Range concepts

    template <typename T>
    concept InputSpan = std::ranges::contiguous_range<T>
        && ByteType<std::ranges::range_value_t<T>>
        && requires (const T& t, std::ranges::range_value_t<T>& v) {
            { v = *std::ranges::begin(t) };
        };

    template <typename T>
    concept OutputSpan = std::ranges::contiguous_range<T>
        && ByteType<std::ranges::range_value_t<T>>
        && requires (T& t, const std::ranges::range_value_t<T>& v) {
            { *std::ranges::begin(t) = v };
        };

    template <typename T>
    concept OutputBuffer = OutputSpan<T>
        && requires (T& t, std::size_t n, const std::ranges::range_value_t<T>& v) {
            { t.resize(n, v) };
        };

    // Constants

    constexpr std::string_view ascii_whitespace = "\t\n\r ";
    constexpr std::uint8_t max8 = static_cast<std::uint8_t>(~ std::uint8_t{0});
    constexpr std::uint16_t max16 = static_cast<std::uint16_t>(~ std::uint16_t{0});
    constexpr std::uint32_t max32 = ~ std::uint32_t{0};
    constexpr std::uint64_t max64 = ~ std::uint64_t{0};
    constexpr std::size_t npos = ~ 0uz;

    // Comparison utilities

    template <typename T, std::strict_weak_order<T, T> Compare>
    constexpr const T& first_by(const T& x, const T& y, Compare&& cmp) {
        return cmp(y, x) ? y : x;
    }

    template <typename T, std::strict_weak_order<T, T> Compare>
    constexpr const T& second_by(const T& x, const T& y, Compare&& cmp) {
        return cmp(y, x) ? x : y;
    }

    template <typename T, std::strict_weak_order<T, T> Compare = std::less<T>>
    constexpr void sort_by(T& x, T& y, Compare&& cmp = {}) {
        if (cmp(y, x)) {
            std::swap(x, y);
        }
    }

    // Lookup utilities

    template <typename Map>
    const typename Map::mapped_type& lookup(const Map& map, const typename Map::key_type& key,
            const typename Map::mapped_type& default_value = {}) {
        auto it = map.find(key);
        if (it == map.end()) {
            return default_value;
        } else {
            return it->second;
        }
    }

    // Metaprogramming utilities

    template <typename> constexpr bool dependent_false = false;

    namespace Detail {

        template <auto> class UseNontypeParameter {};

    }

    template <typename T>
    concept MaybeNontypeParameter = requires {
        Detail::UseNontypeParameter<T{}>{};
    };

}
