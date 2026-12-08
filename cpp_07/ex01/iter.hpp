
#pragma once
#include <cstddef>

template <typename T, typename F>
void iter(T *addr, const std::size_t size, F function) {
    std::size_t i = 0;

    while (i < size)
    {
        function(addr[i]);
        i++;
    }
}
