#pragma once
#include "raylibconvert.h"
#include "GameEntity.h"
#include "Launcher.h"

class Projectile : public GameEntity
{
protected:
    cyclone::CollisionSphere sphere;
	::Color color_ {  };

public:
    Projectile();
    

    virtual void configurePhysics() = 0;

    void fire( ShotSettings settings);

    void draw() const override;

    void registerPhysics() override;

    void  applyProfile(cyclone::real radius, cyclone::real mass, ::Color color);

    cyclone::CollisionSphere* getSphere()
    {
        return &sphere;
    }
};