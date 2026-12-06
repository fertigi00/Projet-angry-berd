#pragma once

#include"../Cyclone/include/cyclone.h"

enum class ProjectileKind
{
    Standard,
    Heavy
};

struct ShotSettings
{
    cyclone::Vector3 origin;
    cyclone::Vector3 direction;

    float speed = 8.0f;
	const float length = speed * 0.4f;
    

    ProjectileKind projectileKind = ProjectileKind::Standard;

    cyclone::Vector3 initialVelocity()  const
    {
        return cyclone::Vector3{
            direction.x * speed,
            direction.y * speed,
            direction.z * speed
        };
    }
};
