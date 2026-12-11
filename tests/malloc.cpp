#include <array>
#include <print>

#include "noxx/malloc.hpp"

namespace {
auto heap = std::array<std::byte, 4096>();
}

auto main() -> int {
    // misaligned on purpose
    noxx::set_heap(heap.data() + 3, heap.size() - 3);

    auto ptrs = std::array<void*, 8>();
    auto size = 1;
    for(auto& ptr : ptrs) {
        ptr = noxx::malloc(size);
        if(ptr == nullptr || (usize)ptr % __STDCPP_DEFAULT_NEW_ALIGNMENT__ != 0) {
            std::println("bad allocation {} size={}", ptr, size);
            return 1;
        }
        size += 100;
    }
    std::println("after alloc");
    noxx::dump_state();
    for(auto n : {2, 0, 4, 5, 3, 6, 1, 7}) {
        noxx::dump_state();
        noxx::free(ptrs[n]);
    }
    std::println("after free");
    noxx::dump_state();
    return 0;
}
