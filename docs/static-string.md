# Static String

_[Core utility library by Ross Smith](index.html)_

```c++
#include "rs-core/static-string.hpp"
namespace RS;
```

## Contents

* TOC
{:toc}

## Static string class

This is a compile-time string, usable as a template parameter, based on [an
idea by Braden Ganetsky](https://blog.ganets.ky/StaticString/).

```c++
template <std::size_t N>
struct StaticString {

    static constexpr std::size_t length = N;

    std::array<char, N + 1> chars;

    constexpr StaticString(const char (&src)[N + 1]) noexcept;

    constexpr const char* begin() const noexcept;
    constexpr const char* end() const noexcept;
    constexpr bool empty() const noexcept;
    constexpr std::size_t size() const noexcept;
    std::string str() const noexcept;
    constexpr std::string_view view() const noexcept;
    constexpr operator std::string_view() const noexcept;

};
```

Static string type. The constructor expects a quoted string literal. The
string in the `chars` array is always null terminated. Behaviour is undefined
if this array is written to.

```c++
template <std::size_t N>
    StaticString(const char (&)[N]) -> StaticString<N - 1>;
```

Deduction guide. This allows raw string literals to be used as template
arguments in a slot that expects a static string.

```c++
template <std::size_t M, std::size_t N>
    constexpr bool operator==(const StaticString<M>& s,
        const StaticString<N>& t) noexcept;
template <std::size_t M, std::size_t N>
    constexpr bool operator!=(const StaticString<M>& s,
        const StaticString<N>& t) noexcept;
template <std::size_t M, std::size_t N>
    constexpr bool operator<(const StaticString<M>& s,
        const StaticString<N>& t) noexcept;
template <std::size_t M, std::size_t N>
    constexpr bool operator>(const StaticString<M>& s,
        const StaticString<N>& t) noexcept;
template <std::size_t M, std::size_t N>
    constexpr bool operator<=(const StaticString<M>& s,
        const StaticString<N>& t) noexcept;
template <std::size_t M, std::size_t N>
    constexpr bool operator>=(const StaticString<M>& s,
        const StaticString<N>& t) noexcept;
template <std::size_t M, std::size_t N>
    constexpr std::strong_ordering operator<=>(const StaticString<M>& s,
        const StaticString<N>& t) noexcept;
```

Comparison operators.

```c++
template <std::size_t N>
    struct std::formatter<RS::StaticString<N>>;
```

Formatter. This recognises the same formatting flags as the standard string
view formatter.

```c++
template <std::size_t N>
    struct std::hash<RS::StaticString<N>>;
```

Hash function. This returns the same hash as the standard string view hash.
