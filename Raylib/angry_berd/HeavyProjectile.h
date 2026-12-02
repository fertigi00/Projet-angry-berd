#pragma once

#include "Projectile.h"

class HeavyProjectile final : public Projectile
{
public:
    HeavyProjectile() { configurePhysics(); }

    explicit HeavyProjectile(const ShotSettings& settings)
    {
        configurePhysics();
        fire(settings);
    }

    void configurePhysics() override { applyProfile(0.8f, 0.36f, DARKPURPLE); }
};