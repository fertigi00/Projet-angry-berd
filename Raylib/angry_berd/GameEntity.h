#pragma once

#include "pch.h"
#include "../Cyclone/include/body.h"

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