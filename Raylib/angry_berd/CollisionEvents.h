#pragma once
#include "EntityId.h"
#include "../Cyclone/include/core.h"

struct CollisionEvent
{
    EntityId a;                    
    EntityId b;
    cyclone::real closingSpeed; 
};

class ICollisionListener
{
public:
    virtual ~ICollisionListener() = default;
    virtual void onCollisionEnter(const CollisionEvent& event) = 0;
};