#pragma once

#include "Projectile.h"

class StandardProjectile final : public Projectile
{
public:
    StandardProjectile() { configurePhysics(); }

    explicit StandardProjectile(const ShotSettings& settings)
    {
        configurePhysics();
        fire(settings);
    }

    void configurePhysics() override { applyProfile(0.5f, 0.28f, BLUE); }
};