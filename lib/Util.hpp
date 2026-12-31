#pragma once

#include "Exceptions.hpp"
#include <algorithm>
#include <cstddef>
#include <memory>

class Directory;

struct directory_remap {
    const Directory* oldDir;
    Directory* newDir;
};

[[nodiscard]] inline std::size_t growByHalf(std::size_t capacity) noexcept {
    if (capacity == 0) {
        return 8;
    }

    std::size_t newCapacity = (capacity * 3) / 2;
    if (newCapacity <= capacity) {
        return capacity + 1;
    }
    return newCapacity;
}

template <typename T>
[[nodiscard]] std::unique_ptr<T[]> resizeArray(std::unique_ptr<T[]> oldArray, std::size_t copyCount, std::size_t newCount) {
    if (newCount == 0) {
        return nullptr;
    }

    std::unique_ptr<T[]> newArray = std::make_unique<T[]>(newCount);
    if (oldArray && copyCount > 0) {
        std::move(oldArray.get(), oldArray.get() + copyCount, newArray.get());
    }
    return newArray;
}
