#pragma once

#include "Block.h"


class CageBlock final : public Block
{
public:
    CageBlock() : Block(DARKGRAY) { configurePhysics(); }

    void configurePhysics() override
    {
        setupStaticBox(cyclone::Vector3(static_cast<cyclone::real>(0.7), static_cast<cyclone::real>(1.3), 1),
            cyclone::Vector3(static_cast<cyclone::real>(3.6), static_cast<cyclone::real>(0.65), 0));
    }
};

