#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <utility>
#include "EntityId.h"

template<typename T, std::size_t Capacity>
class ObjectPool
{
    struct Slot
    {
        std::optional<T> object;
        std::uint64_t generation = 1;
    };

    std::array<Slot, Capacity> slots{};

    static void release(Slot& slot)
    {
        ++slot.generation;      // old handles stop working
        slot.object.reset();
    }

public:
    ObjectPool() = default;
    ObjectPool(const ObjectPool&) = delete;
    ObjectPool& operator=(const ObjectPool&) = delete;

    std::optional<EntityId> create(T object)
    {
        for (std::size_t i = 0; i < Capacity; ++i)
        {
            Slot& slot = slots[i];
            if (!slot.object)
            {
                slot.object.emplace(std::move(object));
                return EntityId{ i, slot.generation };
            }
        }
        return std::nullopt;
    }

    T* get(EntityId id)
    {
        if (id.index >= Capacity)
            return nullptr;

        Slot& slot = slots[id.index];

        if (!slot.object || slot.generation != id.generation)
            return nullptr;

        return &*slot.object;
    }

    bool destroy(EntityId id)
    {
        if (!get(id))
            return false;

        release(slots[id.index]);
        return true;
    }

    template<typename Function>
    void forEach(Function function)
    {
        for (std::size_t i = 0; i < Capacity; ++i)
        {
            Slot& slot = slots[i];
            if (slot.object)
                function(EntityId{ i, slot.generation }, *slot.object);
        }
    }

    void clear()
    {
        for (Slot& slot : slots)
            if (slot.object)
                release(slot);
    }
};