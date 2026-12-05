#pragma once
#include "GameEntity.h"
#include "raylib.h"
#include "rlgl.h"
#include "raylibconvert.h"
#include "PhysicsWorld.h"

struct BoxShape
{
    cyclone::Vector3 position;
    cyclone::Quaternion orientation;
    cyclone::Vector3 halfSize;
};

// Abstract dynamic box: a rigid body that composes a CollisionBox.
class Block : public GameEntity
{
    cyclone::CollisionBox box;
    PhysicsWorld* world = nullptr;
    ::Color color;

protected:
    explicit Block(::Color color) : color(color) {}

    void setupBox(const cyclone::Vector3& fullSize, cyclone::real mass,
        const cyclone::Vector3& center)
    {
        const cyclone::Vector3 half = fullSize * static_cast<cyclone::real>(0.5);

        body.setPosition(center);
        body.setOrientation(1, 0, 0, 0);
        body.setVelocity(0, 0, 0);
        body.setRotation(0, 0, 0);
        body.setMass(mass);

        cyclone::Matrix3 inertia;
        inertia.setBlockInertiaTensor(half, mass);
        body.setInertiaTensor(inertia);

        body.setDamping(static_cast<cyclone::real>(0.98), static_cast<cyclone::real>(0.85));
        body.setAcceleration(0, static_cast<cyclone::real>(-9.81), 0);
        body.setCanSleep(false);
        body.setAwake(true);
        body.clearAccumulators();
        body.calculateDerivedData();

        box.body = &body;
        box.halfSize = half;
        box.calculateInternals();
    }

public:
    ~Block() override              // unregister before destruction
    {
        if (world) world->remove(box);
    }

    Block(const Block&) = delete;
    Block& operator=(const Block&) = delete;

    virtual void configurePhysics() = 0;

    void registerPhysics() override {}      // required by GameEntity

    void registerPhysics(PhysicsWorld& target)
    {
        if (world) world->remove(box);
        world = &target;
        world->add(box);
    }

    void draw() const override
    {
        float transform[16];
        body.getGLTransform(transform);

        const float x = static_cast<float>(box.halfSize.x * 2);
        const float y = static_cast<float>(box.halfSize.y * 2);
        const float z = static_cast<float>(box.halfSize.z * 2);

        rlPushMatrix();
        rlMultMatrixf(transform);
        DrawCube({ 0, 0, 0 }, x, y, z, color);
        DrawCubeWires({ 0, 0, 0 }, x, y, z, BLACK);
        rlPopMatrix();
    }

    BoxShape getBoxShape() const
    {
        return { body.getPosition(), body.getOrientation(), box.halfSize };
    }
};