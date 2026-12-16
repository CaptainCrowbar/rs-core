#pragma once

#include "rs-core/arithmetic.hpp"
#include "rs-core/character.hpp"
#include "rs-core/format.hpp"
#include "rs-core/global.hpp"
#include "rs-core/hash.hpp"
#include "rs-core/mp-integer.hpp"
#include <algorithm>
#include <cstddef>
#include <compare>
#include <concepts>
#include <format>
#include <functional>
#include <iterator>
#include <limits>
#include <optional>
#include <ranges>
#include <stdexcept>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>

namespace RS {

    template <SignedIntegral T>
    class Rational {

    public:

        using integer_type = T;

        constexpr Rational() = default;
        constexpr Rational(T t): num_(t), den_(1) {}
        constexpr Rational(T n, T d): num_(n), den_(d) { reduce(); }
        constexpr Rational(T i, T n, T d);
        template <std::signed_integral U> constexpr Rational(U u): Rational{T{u}} {}
        explicit Rational(std::string_view str);

        constexpr T num() const { return num_; }
        constexpr T den() const { return den_; }
        constexpr Rational abs() const { return num_ >= T{0} ? *this : - *this; }
        constexpr Rational inverse() const { return num_ >= T{0} ? unchecked(den_, num_) : unchecked(- den_, - num_); }
        constexpr T sign() const noexcept { return num_ > T{0} ? T{1} : num_ == T{0} ? T{0} : T{-1}; }
        constexpr T whole() const;
        constexpr Rational fraction() const;
        constexpr T truncate() const;
        constexpr Rational signed_fraction() const;
        constexpr T round_td() const;
        constexpr T round_tt() const;
        constexpr T round_tu() const;
        constexpr std::size_t hash() const noexcept { std::hash<T> ht; return hash_mix(ht(num_), ht(den_)); }
        std::string mixed() const;
        std::string to_string() const;
        template <FloatingPoint U> U to_floating() const;

        constexpr explicit operator bool() const noexcept { return num_ != T{0}; }
        constexpr bool operator!() const noexcept { return num_ == T{0}; }
        constexpr Rational operator+() const { return *this; }
        constexpr Rational operator-() const { return unchecked(- num_, den_); }

        static std::optional<Rational> parse(std::string_view str);

    private:

        T num_{0};
        T den_{1}; // Always positive

        constexpr void reduce();

        constexpr static Rational unchecked(T n, T d);

    };

    using IntRational = Rational<int>;
    using MPRational = Rational<Integer>;

    template <SignedIntegral T>
    constexpr Rational<T>::Rational(T i, T n, T d):
    num_(i * d), den_(d) {
        num_ += i < T{0} ? - n : n;
        reduce();
    }

    template <SignedIntegral T>
    Rational<T>::Rational(std::string_view str) {
        auto r = parse(str);
        if (! r) {
            throw std::invalid_argument(std::format("Invalid rational: {:?}", str));
        }
        *this = std::move(*r);
    }

    template <SignedIntegral T>
    constexpr T Rational<T>::whole() const {
        auto abs_this = abs();
        auto quo = abs_this.num_ / abs_this.den_;
        auto rem = abs_this.num_ % abs_this.den_;
        if (num_ < T{0}) {
            quo = - quo;
            if (rem != T{0}) {
                quo -= T{1};
            }
        }
        return quo;
    }

    template <SignedIntegral T>
    constexpr Rational<T> Rational<T>::fraction() const {
        auto abs_this = abs();
        auto rem = abs_this.num_ % abs_this.den_;
        if (rem == T{0}) {
            return {};
        }
        if (num_ < T{0}) {
            rem = den_ - rem;
        }
        return {rem, den_};
    }

    template <SignedIntegral T>
    constexpr T Rational<T>::truncate() const {
        auto abs_this = abs();
        auto quo = abs_this.num_ / abs_this.den_;
        if (num_ < T{0}) {
            quo = - quo;
        }
        return quo;
    }

    template <SignedIntegral T>
    constexpr Rational<T> Rational<T>::signed_fraction() const {
        auto abs_this = abs();
        auto rem = abs_this.num_ % abs_this.den_;
        if (num_ < T{0}) {
            rem = - rem;
        }
        return {rem, den_};
    }

    template <SignedIntegral T>
    constexpr T Rational<T>::round_td() const {
        static const Rational half {T{1}, T{2}};
        auto w = whole();
        auto f = fraction();
        if (f > half) {
            w += T{1};
        }
        return w;
    }

    template <SignedIntegral T>
    constexpr T Rational<T>::round_tt() const {
        if (sign() >= T{0}) {
            return round_td();
        } else {
            return round_tu();
        }
    }

    template <SignedIntegral T>
    constexpr T Rational<T>::round_tu() const {
        static const Rational half {T{1}, T{2}};
        auto w = whole();
        auto f = fraction();
        if (f >= half) {
            w += T{1};
        }
        return w;
    }

    template <SignedIntegral T>
    std::string Rational<T>::mixed() const {

        if (num_ == T{0}) {
            return "0";
        }

        std::string out;

        if (num_ < T{0}) {
            out += '-';
        }

        auto abs_this = abs();
        auto quo = abs_this.num_ / abs_this.den_;
        auto rem = abs_this.num_ % abs_this.den_;

        if (quo != T{0}) {
            std::format_to(std::back_inserter(out), "{}", quo);
            if (rem != T{0}) {
                out += ' ';
            }
        }

        if (rem != T{0}) {
            std::format_to(std::back_inserter(out), "{}/{}", rem, den_);
        }

        return out;

    }

    template <SignedIntegral T>
    std::string Rational<T>::to_string() const {
        if (den_ == T{1}) {
            return std::format("{}", num_);
        } else {
            return std::format("{}/{}", num_, den_);
        }
    }

    template <SignedIntegral T>
    template <FloatingPoint U>
    U Rational<T>::to_floating() const {
        auto n = static_cast<U>(num_);
        auto d = static_cast<U>(den_);
        return n / d;
    }

    template <SignedIntegral T>
    constexpr Rational<T> operator+(const Rational<T>& x, const Rational<T>& y) {
        auto multiple = lcm(x.den(), y.den());
        auto lhs = x.num() * (multiple / x.den());
        auto rhs = y.num() * (multiple / y.den());
        return {lhs + rhs, multiple};
    }

    template <SignedIntegral T>
    constexpr Rational<T> operator-(const Rational<T>& x, const Rational<T>& y) {
        return x + - y;
    }

    template <SignedIntegral T>
    constexpr Rational<T> operator*(const Rational<T>& x, const Rational<T>& y) {
        return Rational<T>{x.num() * y.num(), x.den() * y.den()};
    }

    template <SignedIntegral T>
    constexpr Rational<T> operator/(const Rational<T>& x, const Rational<T>& y) {
        return x * y.inverse();
    }

    template <SignedIntegral T>
    constexpr Rational<T> operator+(const Rational<T>& x, T y) {
        return x + Rational<T>{y};
    }

    template <SignedIntegral T>
    constexpr Rational<T> operator-(const Rational<T>& x, T y) {
        return x - Rational<T>{y};
    }

    template <SignedIntegral T>
    constexpr Rational<T> operator*(const Rational<T>& x, T y) {
        return x * Rational<T>{y};
    }

    template <SignedIntegral T>
    constexpr Rational<T> operator/(const Rational<T>& x, T y) {
        return x / Rational<T>{y};
    }

    template <SignedIntegral T, std::signed_integral U>
    constexpr Rational<T> operator+(const Rational<T>& x, U y) {
        return x + Rational<T>{y};
    }

    template <SignedIntegral T, std::signed_integral U>
    constexpr Rational<T> operator-(const Rational<T>& x, U y) {
        return x - Rational<T>{y};
    }

    template <SignedIntegral T, std::signed_integral U>
    constexpr Rational<T> operator*(const Rational<T>& x, U y) {
        return x * Rational<T>{y};
    }

    template <SignedIntegral T, std::signed_integral U>
    constexpr Rational<T> operator/(const Rational<T>& x, U y) {
        return x / Rational<T>{y};
    }

    template <SignedIntegral T>
    constexpr Rational<T> operator+(T x, const Rational<T>& y) {
        return Rational<T>{x} + y;
    }

    template <SignedIntegral T>
    constexpr Rational<T> operator-(T x, const Rational<T>& y) {
        return Rational<T>{x} - y;
    }

    template <SignedIntegral T>
    constexpr Rational<T> operator*(T x, const Rational<T>& y) {
        return Rational<T>{x} * y;
    }

    template <SignedIntegral T>
    constexpr Rational<T> operator/(T x, const Rational<T>& y) {
        return Rational<T>{x} / y;
    }

    template <std::signed_integral T, SignedIntegral U>
    constexpr Rational<U> operator+(T x, const Rational<U>& y) {
        return Rational<U>{x} + y;
    }

    template <std::signed_integral T, SignedIntegral U>
    constexpr Rational<U> operator-(T x, const Rational<U>& y) {
        return Rational<U>{x} - y;
    }

    template <std::signed_integral T, SignedIntegral U>
    constexpr Rational<U> operator*(T x, const Rational<U>& y) {
        return Rational<U>{x} * y;
    }

    template <std::signed_integral T, SignedIntegral U>
    constexpr Rational<U> operator/(T x, const Rational<U>& y) {
        return Rational<U>{x} / y;
    }

    template <SignedIntegral T>
    constexpr Rational<T>& operator+=(Rational<T>& x, const Rational<T>& y) {
        return x = x + y;
    }

    template <SignedIntegral T>
    constexpr Rational<T>& operator-=(Rational<T>& x, const Rational<T>& y) {
        return x = x - y;
    }

    template <SignedIntegral T>
    constexpr Rational<T>& operator*=(Rational<T>& x, const Rational<T>& y) {
        return x = x * y;
    }

    template <SignedIntegral T>
    constexpr Rational<T>& operator/=(Rational<T>& x, const Rational<T>& y) {
        return x = x / y;
    }

    template <SignedIntegral T>
    constexpr Rational<T>& operator+=(Rational<T>& x, T y) {
        return x += Rational<T>{y};
    }

    template <SignedIntegral T>
    constexpr Rational<T>& operator-=(Rational<T>& x, T y) {
        return x -= Rational<T>{y};
    }

    template <SignedIntegral T>
    constexpr Rational<T>& operator*=(Rational<T>& x, T y) {
        return x *= Rational<T>{y};
    }

    template <SignedIntegral T>
    constexpr Rational<T>& operator/=(Rational<T>& x, T y) {
        return x /= Rational<T>{y};
    }

    template <SignedIntegral T, std::signed_integral U>
    constexpr Rational<T>& operator+=(Rational<T>& x, U y) {
        return x += Rational<T>{y};
    }

    template <SignedIntegral T, std::signed_integral U>
    constexpr Rational<T>& operator-=(Rational<T>& x, U y) {
        return x -= Rational<T>{y};
    }

    template <SignedIntegral T, std::signed_integral U>
    constexpr Rational<T>& operator*=(Rational<T>& x, U y) {
        return x *= Rational<T>{y};
    }

    template <SignedIntegral T, std::signed_integral U>
    constexpr Rational<T>& operator/=(Rational<T>& x, U y) {
        return x /= Rational<T>{y};
    }

    template <SignedIntegral T>
    constexpr bool operator==(const Rational<T>& x, const Rational<T>& y) noexcept {
        return x.num() == y.num() && x.den() == y.den();
    }

    template <SignedIntegral T>
    constexpr std::strong_ordering operator<=>(const Rational<T>& x, const Rational<T>& y) noexcept {
        auto multiple = lcm(x.den(), y.den());
        auto lhs = x.num() * (multiple / x.den());
        auto rhs = y.num() * (multiple / y.den());
        return lhs <=> rhs;
    }

    template <SignedIntegral T>
    constexpr bool operator==(const Rational<T>& x, T y) noexcept {
        return x.num() == y && x.den() == T{1};
    }

    template <SignedIntegral T>
    constexpr std::strong_ordering operator<=>(const Rational<T>& x, T y) noexcept {
        return x.num() <=> y * x.den();
    }

    template <SignedIntegral T, std::signed_integral U>
    constexpr bool operator==(const Rational<T>& x, U y) noexcept {
        return x.num() == T{y} && x.den() == T{1};
    }

    template <SignedIntegral T, std::signed_integral U>
    constexpr std::strong_ordering operator<=>(const Rational<T>& x, U y) noexcept {
        return x.num() <=> T{y} * x.den();
    }

    template <SignedIntegral T>
    std::optional<Rational<T>> Rational<T>::parse(std::string_view str) {

        static const auto t_parser = [] (std::string_view s) {
            if constexpr (std::integral<T>) {
                return parse_number_maybe<T>(s);
            } else if constexpr (std::same_as<T, Integer>) {
                return Integer::parse(s);
            } else {
                static_assert(dependent_false<T>, "Not supported");
            }
        };

        if (str.empty()) {
            return {};
        }

        std::string_view int_str, num_str, den_str;
        auto tail = str;
        auto space_pos = str.find_first_of(" \t");

        if (space_pos == 0) {
            return {};
        }

        if (space_pos != npos) {
            int_str = str.substr(0, space_pos);
            auto next_pos = str.find_first_not_of(" \t", space_pos);
            if (next_pos == npos) {
                return {};
            }
            tail = str.substr(next_pos);
        }

        auto slash_pos = tail.find('/');

        if (slash_pos == 0 || slash_pos == tail.size() - 1) {
            return {};
        } else if (slash_pos != npos) {
            num_str = tail.substr(0, slash_pos);
            den_str = tail.substr(slash_pos + 1);
        } else if (! int_str.empty()) {
            return {};
        } else {
            num_str = tail;
        }

        std::optional<T> i{0};
        std::optional<T> n{0};
        std::optional<T> d{1};

        if (! int_str.empty()) {
            i = t_parser(int_str);
        }

        if (! num_str.empty()) {
            n = t_parser(num_str);
        }

        if (! den_str.empty()) {
            d = t_parser(den_str);
        }

        if (i && n && d) {
            return Rational{*i, *n, *d};
        } else {
            return {};
        }

    }

    template <SignedIntegral T>
    constexpr void Rational<T>::reduce() {
        if (den_ < T{0}) {
            num_ = - num_;
            den_ = - den_;
        }
        auto common = gcd(num_, den_);
        num_ /= common;
        den_ /= common;
    }

    template <SignedIntegral T>
    constexpr Rational<T> Rational<T>::unchecked(T n, T d) {
        Rational r;
        r.num_ = n;
        r.den_ = d;
        return r;
    }

}

template <std::signed_integral T, std::signed_integral U>
struct std::common_type<RS::Rational<T>, RS::Rational<U>> {
    using type = RS::Rational<std::common_type_t<T, U>>;
};

template <std::signed_integral T>
struct std::common_type<RS::Rational<T>, RS::Rational<RS::Integer>> {
    using type = RS::Rational<RS::Integer>;
};

template <std::signed_integral T, std::integral U>
struct std::common_type<RS::Rational<T>, U> {
    using type = RS::Rational<std::make_signed_t<std::common_type_t<T, U>>>;
};

template <std::signed_integral T, RS::Mpitype M>
struct std::common_type<RS::Rational<T>, M> {
    using type = RS::Rational<RS::Integer>;
};

template <std::integral T>
struct std::common_type<RS::Rational<RS::Integer>, T> {
    using type = RS::Rational<RS::Integer>;
};

template <RS::Mpitype M>
struct std::common_type<RS::Rational<RS::Integer>, M> {
    using type = RS::Rational<RS::Integer>;
};

template <typename T, RS::SignedIntegral U>
struct std::common_type<T, RS::Rational<U>>:
std::common_type<RS::Rational<U>, T> {};

template <RS::SignedIntegral T>
struct std::formatter<RS::Rational<T>>:
RS::CommonFormatter {

    std::string flags;

    template <typename ParseContext>
    constexpr auto parse(ParseContext& ctx) {
        auto out = parse_helper(ctx, "+mvV", &flags);
        if (std::ranges::count_if(flags, RS::ascii_isalpha) > 1) {
            throw std::format_error{"Invalid format"};
        }
        return out;
    }

    template <typename FormatContext>
    auto format(const RS::Rational<T>& r, FormatContext& ctx) const {
        if (flags.contains('+') && r.sign() >= 0) {
            *ctx.out() = '+';
        }
        if (flags.contains('m')) {
            write_out(r.mixed(), ctx.out());
        } else {
            write_out(r.to_string(), ctx.out());
            if (flags.contains('V') && r.den() == 1) {
                write_out("/1", ctx.out());
            }
        }
        return ctx.out();
    }

};

template <RS::SignedIntegral T>
struct std::hash<RS::Rational<T>> {
    std::size_t operator()(const RS::Rational<T>& r) const noexcept { return r.hash(); }
};

template <RS::SignedIntegral T>
class std::numeric_limits<RS::Rational<T>>:
public std::numeric_limits<T> {

private:

    using L = std::numeric_limits<T>;
    using R = RS::Rational<T>;

public:

    static constexpr bool is_integer  = false;
    static constexpr bool is_modulo   = false;
    static constexpr bool is_rational = true;
    static constexpr bool is_signed   = true;

    static auto lowest()  { return static_cast<R>(L::lowest()); }
    static auto max()     { return static_cast<R>(L::max()); }
    static auto min()     { return static_cast<R>(L::min()); }

};
