#include "pch.h"
#include "camera.h"
#include <cmath>
cameraManager::cameraManager(Vector3 tgt, float dist)
    : target(tgt), distance(dist), horizontal(0.0f), vertical(0.3f),
    zoomSpeed(2.0f), rotateSpeed(0.01f)
{
    // paramettre de la caméra Raylib
    Camera.position = { 0, 0, dist };   
    Camera.target = target;          
    Camera.up = { 0, 1, 0 };          
    Camera.fovy = 60.0f;              // Champ de vision
    Camera.projection = CAMERA_PERSPECTIVE;
}

void cameraManager::update(){

    if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
        horizontal += GetMouseDelta().x * rotateSpeed; 
        vertical += GetMouseDelta().y * rotateSpeed; 
    }

    // Limite la rotation verticale pour éviter les retournements

    if (vertical > -1.4f)
    if (vertical < 1.4f)

    distance -= GetMouseWheelMove() * zoomSpeed;

    if (distance > 2.0f)
    if (distance < 50.0f)
    // Calcul de la position orbitale (sphère autour de la cible)
    Camera.position.x = target.x + distance * cosf(vertical) * sinf(horizontal);
    Camera.position.y = target.y + distance * sinf(vertical);
    Camera.position.z = target.z + distance * cosf(vertical) * cosf(horizontal);

    Camera.target = target; // Toujours regarder la cible
}

void cameraManager::Begin()
{
    BeginMode3D(Camera);
}

void cameraManager::End()
{
    EndMode3D();
}
