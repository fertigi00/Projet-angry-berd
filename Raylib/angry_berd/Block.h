#pragma once
#include "GameEntity.h"
#include "raylib.h"
#include "raylibconvert.h"

class CubeEntity : public GameEntity
{
public:
    CubeEntity()
    {
        body.setPosition(0.0f, 10.0f, 0.0f);
    }

    void draw() const override
    {
        const ::Vector3 pos = toRaylib(body.getPosition());

        DrawCube(pos, 2.0f, 2.0f, 2.0f, RED);
        DrawCubeWires(pos, 2.0f, 2.0f, 2.0f, MAROON);
    }

    void registerPhysics() override {}
};