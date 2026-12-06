#pragma once

#include <algorithm>
#include <functional>
#include <vector>
#include "Block.h"
#include "CollisionEvents.h"
#include "PhysicsWorld.h"

// Breaks watched entities when a hit is hard enougf.
class DamageSystem : public ICollisionListener
{
    cyclone::real threshold;                // closing speed in m/s
    std::vector<EntityId> watched;
    std::vector<EntityId> pending;          // queued for removal
    std::function<void()> onBreak;

public:
    explicit DamageSystem(cyclone::real threshold = 3)
        : threshold(threshold) {
    }
    void reset()
    {
        watched.clear();
        pending.clear();
    }
    void watch(EntityId id) { watched.push_back(id); }
    void setOnBreak(std::function<void()> callback) { onBreak = std::move(callback); }
    bool hasPending() const { return !pending.empty(); }

    
    void onCollisionEnter(const CollisionEvent& event) override
    {
        if (event.closingSpeed < threshold)
            return;

        for (const EntityId& id : watched)
            if ((event.a == id || event.b == id)
                && std::find(pending.begin(), pending.end(), id) == pending.end())
                pending.push_back(id);
    }

    // call after PhysicsWorld::step: unregister, destroy, sound once
    template<typename Scene>
    void flush(Scene& scene)
    {
        for (const EntityId& id : pending)
        {
            if (scene.destroy(id))
            {
                std::erase(watched, id);
                if (onBreak) onBreak();
            }
        }
        pending.clear();
    }
};