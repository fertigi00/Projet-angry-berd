#pragma once
#include <concepts>
#include <memory>
#include <type_traits>
#include "GameEntity.h"
#include "ObjectPool.h"

template<typename T>
concept ConcreteEntity =
std::derived_from<T, GameEntity> &&
!std::is_abstract_v<T>&&
std::default_initializable<T>;

template<std::size_t Capacity>
class SceneObjects
{
    ObjectPool<std::unique_ptr<GameEntity>, Capacity> pool;

public:
    SceneObjects() = default;
    ~SceneObjects() { clear(); }

    template<ConcreteEntity T>
    std::optional<EntityId> createEntity()
    {
        auto id = pool.create(std::make_unique<T>());
        if (id)
            get(*id)->registerPhysics();
        return id;
    }

    GameEntity* get(EntityId id)
    {
        auto* owner = pool.get(id);
        return owner ? owner->get() : nullptr;
    }

    bool destroy(EntityId id)
    {
        GameEntity* entity = get(id);
        if (!entity)
            return false;

        entity->unregisterPhysics();    // before deletion
        return pool.destroy(id);
    }

    template<typename Function>
    void forEach(Function function)
    {
        pool.forEach([&](EntityId id, auto& owner) { function(id, *owner); });
    }

    void clear()
    {
        
        pool.clear();
    }
};