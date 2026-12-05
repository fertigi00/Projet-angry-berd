#pragma once

#include "PillarBlock.h"
#include "CubeBlock.h"
#include "PhysicsWorld.h"
#include "SceneObjects.h"

class LevelBuilder
{
public:
    template<typename Scene>
    static bool buildPillarCube(Scene& scene, PhysicsWorld& world)
    {
        scene.clear();

        const auto pillar = scene.template createEntity<PillarBlock>();
        const auto cube = scene.template createEntity<CubeBlock>();
        if (!pillar || !cube)
            return false;

        static_cast<Block*>(scene.get(*pillar))->registerPhysics(world);
        static_cast<Block*>(scene.get(*cube))->registerPhysics(world);
        return true;
    }
};