#pragma once

#include <algorithm>
#include <functional>
#include <map>
#include <memory>
#include <unordered_map>
#include <utility>
#include <vector>
#include "../Cyclone/include/world.h"
#include "CollisionEvents.h"
#include "Projectile.h"

// defined in Block.h
inline void collideBoxes(const cyclone::CollisionBox& one,
    const cyclone::CollisionBox& two, cyclone::CollisionData& data);

class PhysicsWorld
{
    using Pair = std::pair<const cyclone::RigidBody*, const cyclone::RigidBody*>;

    std::vector<cyclone::CollisionBox*> boxes;
    std::vector<cyclone::Contact> contacts = std::vector<cyclone::Contact>(1024);

    std::unordered_map<const cyclone::RigidBody*, EntityId> entityByBody;   // body -> entity
    std::map<Pair, cyclone::real> touching;                        // pairs touching last step
    std::vector<ICollisionListener*> listeners;

    EntityId entityOf(const cyclone::RigidBody* body) const
    {
        const auto it = entityByBody.find(body);
        return it == entityByBody.end() ? EntityId{} : it->second;
    }

    static Pair makePair(const cyclone::RigidBody* a, const cyclone::RigidBody* b)
    {
        return std::less<const cyclone::RigidBody*>()(a, b) ? Pair{ a, b } : Pair{ b, a };
    }

    // how fast the two bodies approach each other along the contact normal
    static cyclone::real closingSpeed(const cyclone::Contact& c)
    {
        using cyclone::Vector3;
        auto pointVelocity = [&](const cyclone::RigidBody* body) {
            return body->getVelocity()
                + body->getRotation() % (c.contactPoint - body->getPosition());
            };
        // normal points from body[1] towards body[0]
        const Vector3 relative = pointVelocity(c.body[0]) - pointVelocity(c.body[1]);
        return -(relative * c.contactNormal);
    }

public:
    PhysicsWorld() = default;
    PhysicsWorld(const PhysicsWorld&) = delete;
    PhysicsWorld& operator=(const PhysicsWorld&) = delete;

    void addListener(ICollisionListener* listener) { listeners.push_back(listener); }
    void clearListeners() { listeners.clear(); }
    void add(cyclone::CollisionBox& box, EntityId id = EntityId{})
    {
        if (std::find(boxes.begin(), boxes.end(), &box) == boxes.end())
            boxes.push_back(&box);
        if (id.generation != 0)
            entityByBody[box.body] = id;
    }

    void remove(cyclone::CollisionBox& box)
    {
        std::erase(boxes, &box);
        entityByBody.erase(box.body);
        for (auto it = touching.begin(); it != touching.end();)
            it = (it->first.first == box.body || it->first.second == box.body)
            ? touching.erase(it) : std::next(it);
    }

    void step(const std::vector<std::unique_ptr<Projectile>>& projectiles,
        cyclone::real dt)
    {
        std::vector<cyclone::CollisionSphere*> spheres;

        for (auto* box : boxes)
        {
            box->body->integrate(dt);
            box->calculateInternals();
        }
        for (const auto& p : projectiles)
        {
            p->getBody()->integrate(dt);
            p->getSphere()->calculateInternals();
            spheres.push_back(p->getSphere());
        }

        cyclone::CollisionData data{};
        data.contactArray = contacts.data();
        data.reset(static_cast<unsigned>(contacts.size()));
        data.friction = static_cast<cyclone::real>(0.5);
        data.restitution = 0;
        data.tolerance = static_cast<cyclone::real>(0.01);

        cyclone::CollisionPlane ground{};
        ground.direction = cyclone::Vector3(0, 1, 0);
        ground.offset = 0;

        using Detector = cyclone::CollisionDetector;

        for (std::size_t i = 0; i < boxes.size(); ++i)
        {
            if (data.hasMoreContacts())
                Detector::boxAndHalfSpace(*boxes[i], ground, &data);

            for (std::size_t j = i + 1; j < boxes.size(); ++j)
                collideBoxes(*boxes[i], *boxes[j], data);

            for (auto* sphere : spheres)
                if (data.hasMoreContacts())
                    Detector::boxAndSphere(*boxes[i], *sphere, &data);
        }

        for (std::size_t i = 0; i < spheres.size(); ++i)
        {
            if (data.hasMoreContacts())
                Detector::sphereAndHalfSpace(*spheres[i], ground, &data);

            for (std::size_t j = i + 1; j < spheres.size(); ++j)
                if (data.hasMoreContacts())
                    Detector::sphereAndSphere(*spheres[i], *spheres[j], &data);
        }

        // 1. prepare: closing speed of every pair that involves a scene entity
        std::map<Pair, cyclone::real> now;
        std::map<Pair, EntityId> idsA, idsB;
        for (unsigned k = 0; k < data.contactCount; ++k)
        {
            const cyclone::Contact& c = contacts[k];
            if (!c.body[0] || !c.body[1]) continue;             // ground contact

            const EntityId a = entityOf(c.body[0]), b = entityOf(c.body[1]);
            if (a.generation == 0 && b.generation == 0) continue;

            const Pair key = makePair(c.body[0], c.body[1]);
            const cyclone::real speed = closingSpeed(c);
            const auto it = now.find(key);
            if (it == now.end() || speed > it->second)
                now[key] = speed;
            idsA[key] = a;
            idsB[key] = b;
        }

        // 2. solve
        if (data.contactCount > 0)
        {
            cyclone::ContactResolver resolver(100u, 100u);
            resolver.resolveContacts(contacts.data(), data.contactCount, dt);
        }

        // 3. dispatch "Enter" for pairs that were not touching last step
        for (const auto& [key, speed] : now)
            if (touching.find(key) == touching.end())
            {
                const CollisionEvent event{ idsA[key], idsB[key], speed };
                for (auto* listener : listeners)
                    listener->onCollisionEnter(event);
            }
        touching = std::move(now);
    }
};