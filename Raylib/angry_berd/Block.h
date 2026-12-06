#pragma once
#include "GameEntity.h"
#include "raylib.h"
#include "rlgl.h"
#include "raylibconvert.h"
#include "PhysicsWorld.h"
#include <vector>

struct BoxShape
{
    cyclone::Vector3 position;
    cyclone::Quaternion orientation;
    cyclone::Vector3 halfSize;
};

// Box against box, own separating-axis test: the normal comes from the axes,
// then one contact is added for every corner touching the other box.
inline void collideBoxes(const cyclone::CollisionBox& one,
    const cyclone::CollisionBox& two, cyclone::CollisionData& data)
{
    using cyclone::Vector3;
    using cyclone::real;

    const Vector3 d = one.getAxis(3) - two.getAxis(3);   // centre of two -> one
    Vector3 axes[15];
    int count = 0;
    for (int i = 0; i < 3; ++i) axes[count++] = one.getAxis(i);
    for (int i = 0; i < 3; ++i) axes[count++] = two.getAxis(i);
    const int faceAxes = count;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            axes[count++] = one.getAxis(i) % two.getAxis(j);

    auto radius = [](const cyclone::CollisionBox& box, const Vector3& axis) {
        return box.halfSize.x * real_abs(axis * box.getAxis(0))
            + box.halfSize.y * real_abs(axis * box.getAxis(1))
            + box.halfSize.z * real_abs(axis * box.getAxis(2));
        };

    real best = REAL_MAX;
    Vector3 n;
    for (int i = 0; i < count; ++i)
    {
        Vector3 axis = axes[i];
        const real length = axis.magnitude();
        if (length < static_cast<real>(0.0001)) continue;
        axis *= static_cast<real>(1) / length;

        real overlap = radius(one, axis) + radius(two, axis) - real_abs(d * axis);
        if (overlap < 0) return;                                  // separated
        if (i >= faceAxes) overlap += static_cast<real>(0.001);   // prefer faces
        if (overlap < best)
        {
            best = overlap;
            n = (d * axis < 0) ? axis * static_cast<real>(-1) : axis;
        }
    }
    if (best == REAL_MAX) return;

    const real slack = static_cast<real>(0.02);

    auto corners = [](const cyclone::CollisionBox& box) {
        std::vector<Vector3> out;
        for (int i = 0; i < 8; ++i)
        {
            const Vector3 local(
                (i & 1) ? box.halfSize.x : -box.halfSize.x,
                (i & 2) ? box.halfSize.y : -box.halfSize.y,
                (i & 4) ? box.halfSize.z : -box.halfSize.z);
            out.push_back(box.getTransform().transform(local));
        }
        return out;
        };
    auto inside = [slack](const cyclone::CollisionBox& box, const Vector3& point) {
        const Vector3 p = box.getTransform().transformInverse(point);
        return real_abs(p.x) <= box.halfSize.x + slack
            && real_abs(p.y) <= box.halfSize.y + slack
            && real_abs(p.z) <= box.halfSize.z + slack;
        };

    const std::vector<Vector3> a = corners(one);
    const std::vector<Vector3> b = corners(two);

    real bottomOfOne = a[0] * n;
    real topOfTwo = b[0] * n;
    for (int i = 1; i < 8; ++i)
    {
        if (a[i] * n < bottomOfOne) bottomOfOne = a[i] * n;
        if (b[i] * n > topOfTwo) topOfTwo = b[i] * n;
    }

    std::vector<Vector3> used;
    auto add = [&](const Vector3& point, real depth) {
        if (depth < 0 || !data.hasMoreContacts()) return;
        for (const Vector3& other : used)
            if ((other - point).squareMagnitude() < slack * slack) return;
        used.push_back(point);

        data.contacts->contactPoint = point;
        data.contacts->contactNormal = n;
        data.contacts->penetration = depth;
        data.contacts->setBodyData(one.body, two.body, data.friction, data.restitution);
        data.addContacts(1);
        };

    for (const Vector3& p : b)
        if (inside(one, p)) add(p, p * n - bottomOfOne);
    for (const Vector3& p : a)
        if (inside(two, p)) add(p, topOfTwo - p * n);

    // edge against edge: no corner is inside, use a single contact
    if (used.empty() && data.hasMoreContacts())
    {
        data.contacts->contactPoint = (one.getAxis(3) + two.getAxis(3)) * static_cast<real>(0.5);
        data.contacts->contactNormal = n;
        data.contacts->penetration = best;
        data.contacts->setBodyData(one.body, two.body, data.friction, data.restitution);
        data.addContacts(1);
    }
}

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
    
    void setupStaticBox(const cyclone::Vector3& fullSize, const cyclone::Vector3& center)
    {
        const cyclone::Vector3 half = fullSize * static_cast<cyclone::real>(0.5);

        body.setPosition(center);
        body.setOrientation(1, 0, 0, 0);
        body.setVelocity(0, 0, 0);
        body.setRotation(0, 0, 0);
        body.setInverseMass(0);

        cyclone::Matrix3 noInertia;
        noInertia.setDiagonal(0, 0, 0);
        body.setInverseInertiaTensor(noInertia);

        body.setDamping(1, 1);
        body.setAcceleration(0, 0, 0);
        body.setCanSleep(false);
        body.setAwake(true);
        body.clearAccumulators();
        body.calculateDerivedData();

        box.body = &body;
        box.halfSize = half;
        box.calculateInternals();
    }

public:
    ~Block() override              
    {
        if (world) world->remove(box);
    }

    Block(const Block&) = delete;
    Block& operator=(const Block&) = delete;

    virtual void configurePhysics() = 0;

    void registerPhysics() override {} 

    void registerPhysics(PhysicsWorld& target, EntityId id = EntityId{})
    {
        unregisterPhysics();
        world = &target;
        world->add(box, id);
    }

    void unregisterPhysics()
    {
        if (world) world->remove(box);
        world = nullptr;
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