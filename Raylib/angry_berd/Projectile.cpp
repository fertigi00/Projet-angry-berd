#include "pch.h"
#include "Projectile.h"


Projectile::Projectile()
{
    sphere.body = &body;
}

void Projectile::fire(
    const cyclone::Vector3& position,
    const cyclone::Vector3& velocity)
{
    body.setPosition(position);
    body.setVelocity(velocity);
    body.setRotation(0, 0, 0);

    body.setAwake(true);
    body.setCanSleep(true);

    body.calculateDerivedData();

    sphere.body = &body;
    sphere.calculateInternals();
}

void Projectile::draw() const
{
    cyclone::Vector3 position = body.getPosition();

    ::Vector3 renderPosition = {
        position.x,
        position.y,
        position.z
    };
}

void Projectile::registerPhysics()
{
    sphere.body = &body;

    body.calculateDerivedData();
    sphere.calculateInternals();
}
