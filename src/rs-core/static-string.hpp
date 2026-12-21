#pragma once

#include "rs-core/global.hpp"
#include <algorithm>
#include <array>
#include <compare>
#include <cstddef>
#include <format>
#include <functional>
#include <string>
#include <string_view>

namespace RS {

    template <std::size_t N>
    struct StaticString {

        static constexpr auto length = N;

        std::array<char, N + 1> chars;

        constexpr StaticString(const char (&src)[N + 1]) noexcept { std::copy_n(src, N + 1, chars.begin());}

        constexpr auto begin() const noexcept { return chars.data(); }
        constexpr auto end() const noexcept { return begin() + N; }
        constexpr bool empty() const noexcept { return N == 0; }
        constexpr std::size_t size() const noexcept { return N; }
        std::string str() const noexcept { return {begin(), end()}; }
        constexpr std::string_view view() const noexcept { return {begin(), end()}; }
        constexpr operator std::string_view() const noexcept { return view(); }

    };

    template <std::size_t N>
    StaticString(const char (&)[N]) -> StaticString<N - 1>;

    template <std::size_t M, std::size_t N>
    constexpr bool operator==(const StaticString<M>& s, const StaticString<N>& t) noexcept {
        if constexpr (M == N) {
            return s.chars == t.chars;
        } else {
            return false;
        }
    }

    template <std::size_t M, std::size_t N>
    constexpr auto operator<=>(const StaticString<M>& s, const StaticString<N>& t) noexcept {
        for (auto i = 0uz; i < std::min(M, N); ++i) {
            auto cmp = static_cast<unsigned char>(s.chars[i]) <=> static_cast<unsigned char>(t.chars[i]);
            if (cmp != std::strong_ordering::equal) {
                return cmp;
            }
        }
        return M <=> N;
    }

}

template <std::size_t N>
struct std::formatter<RS::StaticString<N>>:
std::formatter<std::string_view> {
    template <typename FormatContext>
    auto format(const RS::StaticString<N>& s, FormatContext& ctx) const {
        return std::formatter<std::string_view>::format(s.view(), ctx);
    }
};

template <std::size_t N>
struct std::hash<RS::StaticString<N>> {
    std::size_t operator()(const RS::StaticString<N>& s) const noexcept {
        return std::hash<std::string_view>{}(s.view());
    }
};
