#pragma once

#include <cstddef>
#include <cstdint>

struct EntityId
{
    std::size_t index = 0;
    std::uint64_t generation = 0;   // 0 = invalid

    bool operator==(const EntityId&) const = default;
};