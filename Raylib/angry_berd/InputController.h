
#pragma once

#include "ShotSettings.h"
//#include "Projectile.h"
#include "raylib.h"

struct LauncherInput
{
    float yawInput = 0.0f;
    float pitchInput = 0.0f;
    float speedInput = 0.0f;

    bool selectStandard = false;
    bool selectHeavy = false;
    bool isfirelive = false;
};

class InputController
{
public:
    LauncherInput capture() const;
};
