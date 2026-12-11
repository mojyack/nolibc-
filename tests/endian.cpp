#include "noxx/endian.hpp"

#include "noxx/assert.hpp"

namespace {
constexpr auto error_value = false;

auto test_load_store() -> bool {
    u8 buf[12] = {};
    // odd addresses
    noxx::store_le<u16>(buf + 1, 0x1234);
    ensure(buf[1] == 0x34 && buf[2] == 0x12);
    ensure(noxx::load_le<u16>(buf + 1) == 0x1234);
    noxx::store_be<u32>(buf + 3, 0x11223344);
    ensure(buf[3] == 0x11 && buf[6] == 0x44);
    ensure(noxx::load_be<u32>(buf + 3) == 0x11223344);
    ensure(noxx::load_le<u32>(buf + 3) == 0x44332211);
    noxx::store_le<u64>(buf + 3, 0x0102030405060708);
    ensure(noxx::load_le<u64>(buf + 3) == 0x0102030405060708 && buf[3] == 0x08);
    constexpr u8 le[] = {0xcd, 0xab};
    static_assert(noxx::load_le<u16>(le) == 0xabcd);
    return true;
}

// the unaligned types through pointers to odd addresses (-fsanitize=alignment catches a wrong access)
auto test_unaligned() -> bool {
    u8 buf[12]        = {};
    *(uu16*)(buf + 1) = 0xbeef;
    ensure(*(const uu16*)(buf + 1) == 0xbeef);
    *(uu32*)(buf + 3) = 0xdeadbeef;
    const u32 v       = *(const uu32*)(buf + 3);
    ensure(v == 0xdeadbeef);
    *(uu64*)(buf + 1) = 0x0123456789abcdef;
    ensure(*(const uu64*)(buf + 1) == 0x0123456789abcdef);
    return true;
}
} // namespace

auto main() -> int {
    constexpr auto error_value = 1;
    ensure(test_load_store(), "load / store");
    ensure(test_unaligned(), "unaligned");
    return 0;
}
