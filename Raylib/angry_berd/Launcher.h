
#pragma once

#include "InputController.h"
#include "../Cyclone/include/core.h"

class Launcher
{
private:
    float yaw = 0.0f;
    float pitch = 5.0f;
    float speed = 8.0f;

    cyclone::Vector3 origin{ -8.0f, 10.0f, 0.0f };

    ProjectileKind projectileKind =
        ProjectileKind::Standard;

    cyclone::Vector3 calculateDirection() const;

public:

    ShotSettings shotSettings() const;

    void setOrigin(cyclone::Vector3 newOrigin);
    void aim(const LauncherInput& input, float deltaTime);
    float getYaw() const { return yaw; }
    float getPitch() const { return pitch; }
    float getSpeed() const { return speed; }
};
