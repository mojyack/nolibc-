#pragma once
#include "int.hpp"

namespace noxx {
constexpr auto byteswap(const u8 num) -> u8 {
    return num;
}

constexpr auto byteswap(const u16 num) -> u16 {
    return __builtin_bswap16(num);
}

constexpr auto byteswap(const u32 num) -> u32 {
    return __builtin_bswap32(num);
}

constexpr auto byteswap(const u64 num) -> u64 {
    return __builtin_bswap64(num);
}

// little / big endian integers at any address, independent of the host's byte order
template <class T>
constexpr auto load_le(const u8* const p) -> T {
    auto v = T(0);
    for(auto i = int(sizeof(T)) - 1; i >= 0; i -= 1) {
        v = T(v << 8 | p[i]);
    }
    return v;
}

template <class T>
constexpr auto load_be(const u8* const p) -> T {
    auto v = T(0);
    for(auto i = 0; i < int(sizeof(T)); i += 1) {
        v = T(v << 8 | p[i]);
    }
    return v;
}

template <class T>
constexpr auto store_le(u8* const p, const T v) -> void {
    for(auto i = 0; i < int(sizeof(T)); i += 1) {
        p[i] = u8(v >> (8 * i));
    }
}

template <class T>
constexpr auto store_be(u8* const p, const T v) -> void {
    for(auto i = 0; i < int(sizeof(T)); i += 1) {
        p[i] = u8(v >> (8 * (int(sizeof(T)) - 1 - i)));
    }
}
} // namespace noxx
