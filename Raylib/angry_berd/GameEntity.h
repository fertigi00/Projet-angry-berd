#pragma once

#include "pch.h"
#include "../Cyclone/include/body.h"
#include "../Cyclone/include/collide_fine.h"
#include "../Cyclone/include/contacts.h"
#include "../Cyclone/include/core.h"

class GameEntity
{
protected:
    cyclone::RigidBody body;

public:
    virtual ~GameEntity() = default;

    virtual void draw() const = 0;

    virtual void registerPhysics() = 0;

    cyclone::RigidBody* getBody()
    {
        return &body;
    }
};

