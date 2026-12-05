#pragma once

#include "Block.h"

class PillarBlock final : public Block
{
public:
    PillarBlock() : Block(BROWN) { configurePhysics(); }

    void configurePhysics() override
    {
        setupBox(cyclone::Vector3(1, 3, 1), 3,
            cyclone::Vector3(0, static_cast<cyclone::real>(1.5), 0));
    }
};