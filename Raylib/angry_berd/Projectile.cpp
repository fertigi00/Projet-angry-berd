#include "pch.h"
#include "Projectile.h"


Projectile::Projectile()
{
    sphere.body = &body;
	sphere.radius = 1.0f;
}

void Projectile::fire( ShotSettings settings)
{
    body.setPosition(settings.origin);

    body.setVelocity(settings.direction * static_cast<cyclone::real>(settings.speed));
    body.setRotation(0, 0, 0);
	body.setAcceleration(cyclone::Vector3::GRAVITY);
    body.setAwake(true);

    body.calculateDerivedData();
    sphere.calculateInternals();
}

void Projectile::draw() const
{
    DrawSphere(toRaylib(body.getPosition()), static_cast<float>(sphere.radius), color_);
}

void Projectile::registerPhysics()
{
    sphere.body = &body;

    body.calculateDerivedData();
    sphere.calculateInternals();
}

void Projectile::applyProfile(cyclone::real radius, cyclone::real mass, ::Color color)
{
	body.setMass(mass);

    const cyclone::real i = static_cast<cyclone::real>(0.4) * mass * radius * radius;
    cyclone::Matrix3 inertia;
    inertia.setDiagonal(i, i, i);
    body.setInertiaTensor(inertia);

    body.setDamping(static_cast<cyclone::real>(0.995),  static_cast<cyclone::real>(0.8));
    body.setAcceleration(cyclone::Vector3::GRAVITY);
    body.setCanSleep(false);
    body.calculateDerivedData();

    sphere.radius = radius;
    color_ = color;
    sphere.calculateInternals();
}
