#pragma once

#include "Projectile.h"

class StandardProjectile : public Projectile
{
public:
    StandardProjectile();

    void configurePhysics() override;
};