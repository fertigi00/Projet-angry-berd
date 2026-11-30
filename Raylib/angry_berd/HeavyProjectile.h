#pragma once

#include "Projectile.h"

class HeavyProjectile : public Projectile
{
public:
    HeavyProjectile();

    void configurePhysics() override;
};