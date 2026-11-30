#pragma once
#include "../Cyclone/include/body.h"
#include "../Cyclone/include/collide_fine.h"
#include "../Cyclone/src/body.cpp"
#include "../Cyclone/src/collide_fine.cpp"
#include "../Cyclone/include/contacts.h"
#include "../Cyclone/src/contacts.cpp"
#include "../Cyclone/include/core.h"
#include "../Cyclone/include/particle.h"

#include "GameEntity.h"

class Projectile : public GameEntity
{
protected:
    cyclone::CollisionSphere sphere;

public:
    Projectile();
    virtual ~Projectile() = default;

    virtual void configurePhysics() = 0;

    void fire(
        const cyclone::Vector3& position,
        const cyclone::Vector3& velocity
    );

    void draw() const override;

    void registerPhysics() override;

    cyclone::CollisionSphere* getSphere()
    {
        return &sphere;
    }
};