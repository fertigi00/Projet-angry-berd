#pragma once

#include "PillarBlock.h"
#include "CubeBlock.h"
#include "PhysicsWorld.h"
#include "SceneObjects.h"
#include "DamageSystem.h"
#include "CageBlock.h"


class LevelBuilder
{
public:
    template<typename Scene>
    static bool buildPillarCube(Scene& scene, PhysicsWorld& world,
        DamageSystem* damage = nullptr)
    {
        scene.clear();

        const auto pillar = scene.template createEntity<PillarBlock>();
        const auto cube = scene.template createEntity<CubeBlock>();
        if (!pillar || !cube)
            return false;

        static_cast<Block*>(scene.get(*pillar))->registerPhysics(world);
        static_cast<Block*>(scene.get(*cube))->registerPhysics(world);

        if (damage)
            damage->watch(*cube);

        return true;
    }

    template<typename Scene>
    static bool buildCage(Scene& scene, PhysicsWorld& world, DamageSystem& damage)
    {
        const auto cage = scene.template createEntity<CageBlock>();
        if (!cage)
            return false;

        static_cast<Block*>(scene.get(*cage))->registerPhysics(world, *cage);
        damage.watch(*cage);
        return true;
    }
};