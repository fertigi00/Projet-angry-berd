#pragma once

#include <algorithm>
#include <memory>
#include <vector>
#include "../Cyclone/include/world.h"
#include "Projectile.h"

// defined in Block.h
inline void collideBoxes(const cyclone::CollisionBox& one,
    const cyclone::CollisionBox& two, cyclone::CollisionData& data);

class PhysicsWorld
{
    std::vector<cyclone::CollisionBox*> boxes;
    std::vector<cyclone::Contact> contacts = std::vector<cyclone::Contact>(1024);

public:
    PhysicsWorld() = default;
    PhysicsWorld(const PhysicsWorld&) = delete;
    PhysicsWorld& operator=(const PhysicsWorld&) = delete;

    void add(cyclone::CollisionBox& box)
    {
        if (std::find(boxes.begin(), boxes.end(), &box) == boxes.end())
            boxes.push_back(&box);
    }

    void remove(cyclone::CollisionBox& box) { std::erase(boxes, &box); }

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

        if (data.contactCount > 0)
        {
            cyclone::ContactResolver resolver(100u, 100u);
            resolver.resolveContacts(contacts.data(), data.contactCount, dt);
        }
    }
};