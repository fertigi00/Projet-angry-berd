#pragma once

#include "Block.h"

class CubeBlock final : public Block
{
public:
    CubeBlock() : Block(RED) { configurePhysics(); }

    void configurePhysics() override
    {
        setupBox(cyclone::Vector3(1, 1, 1), static_cast<cyclone::real>(1.5),
            cyclone::Vector3(0, static_cast<cyclone::real>(3.5), 0));
    }
};