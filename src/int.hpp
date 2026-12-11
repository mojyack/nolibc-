#pragma once

using i8  = char;
using i16 = short;
using i32 = int;
using i64 = long long;
static_assert(sizeof(i8) == 1);
static_assert(sizeof(i16) == 2);
static_assert(sizeof(i32) == 4);
static_assert(sizeof(i64) == 8);

using u8    = unsigned char;
using u16   = unsigned short;
using u32   = unsigned int;
using u64   = unsigned long long;
using usize = decltype(sizeof(void*));
static_assert(sizeof(u8) == 1);
static_assert(sizeof(u16) == 2);
static_assert(sizeof(u32) == 4);
static_assert(sizeof(u64) == 8);

// a value at any address, e.g. *(uu16*)p = v. a packed struct: clang ignores aligned(1) on a typedef when
// it accesses through a pointer and emits a halfword / word access, which faults on cores without
// unaligned access (pi32v2)
namespace noxx {
template <class T>
struct [[gnu::packed]] Unaligned {
    T value;

    constexpr operator T() const {
        return value;
    }

    constexpr auto operator=(const T v) -> Unaligned& {
        value = v;
        return *this;
    }
};
} // namespace noxx

using uu8  = noxx::Unaligned<u8>;
using uu16 = noxx::Unaligned<u16>;
using uu32 = noxx::Unaligned<u32>;
using uu64 = noxx::Unaligned<u64>;
static_assert(sizeof(uu32) == 4 && alignof(uu32) == 1);

using uint = unsigned int;

using v32  = volatile u32;
using cv32 = const volatile u32;
