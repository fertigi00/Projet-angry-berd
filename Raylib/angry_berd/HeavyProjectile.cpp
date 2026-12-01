#include "pch.h"
#include "HeavyProjectile.h"


HeavyProjectile::HeavyProjectile()
{
    configurePhysics();
}

void HeavyProjectile::configurePhysics()
{
    const float mass = 2.0f;
    const float radius = 0.36f;

    const float inertia = 0.4f * mass * radius * radius;

    cyclone::Matrix3 inertiaTensor;

    inertiaTensor.setInertiaTensorCoeffs(
        inertia,
        inertia,
        inertia,
        0, 0, 0
    );

    body.setMass(mass);
    body.setInertiaTensor(inertiaTensor);

    body.setDamping(0.99f, 0.8f);

    body.setAcceleration(
        cyclone::Vector3(0, -9.81f, 0)
    );

    sphere.radius = radius;
    sphere.body = &body;

    body.setCanSleep(true);

    registerPhysics();
}