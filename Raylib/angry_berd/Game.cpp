#include "pch.h"
#include "Game.h"
#include "test.h"
#include "InputController.h"
#include "Launcher.h"
#include "raylib.h"
#include "camera.h"
#include "raylibconvert.h"
#include <iostream>
#include "StandardProjectile.h"
#include "HeavyProjectile.h"
#include "Menus.h"
#include "Colision.h"


void Game::Run()
{
	InputController inputController;
	Launcher launcher;
	GameState currentState = STATE_MENU;
	Menu menu({ "Jouer", "Options", "Quitter" });
	const int screenWidth = 800;
	const int screenHeight = 450;
	// Inside your game loop:
	float deltaTime = GetFrameTime();

	

	// Get firing information
	ShotSettings shot = launcher.shotSettings();

	std::vector<std::unique_ptr<Projectile>> projectiles;
	Colision collision;



	
	// Tell the window to use vsync and work on high DPI displays
	SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);

	// Create the window and OpenGL context
	InitWindow(screenWidth, screenHeight, "raylib [core] example - 3d camera free");

	cameraManager cam({ 0,0,0 }, 10.0f);

	Vector3 cubePosition = { 0.0f, 1.0f, 0.0f };
	Vector3 cubeVelocity = { 0.0f, 0.0f, 0.0f };
	const Vector3 cubeHalfSize = { 1.0f, 1.0f, 1.0f };
	

                  // Limit cursor to relative movement inside the window

	SetTargetFPS(60);

	// game loop
	while (!WindowShouldClose())		// run the loop until the user presses ESCAPE or presses the Close button on the window
	{

		float deltaTime = GetFrameTime();

		LauncherInput input = inputController.capture();

		launcher.aim(input, deltaTime);

		// Get firing information
		const ShotSettings shot = launcher.shotSettings();
		cubeVelocity.y -= 9.81f * deltaTime;
		cubePosition.x += cubeVelocity.x * deltaTime;
		cubePosition.y += cubeVelocity.y * deltaTime;
		cubePosition.z += cubeVelocity.z * deltaTime;

		if (collision.IsCollidingWithGround(cubePosition, cubeHalfSize.y))
		{
			collision.ResolveGroundCollision(cubePosition, cubeHalfSize.y);
			cubeVelocity.y = 0.0f;
		}

		for (auto projectile = projectiles.begin(); projectile != projectiles.end();)
		{
			Projectile* currentProjectile = projectile->get();
			currentProjectile->getBody()->integrate(deltaTime);

			const cyclone::Vector3 projectilePosition = currentProjectile->getBody()->getPosition();
			const Vector3 projectilePositionRaylib = toRaylib(projectilePosition);
			const float projectileRadius = static_cast<float>(currentProjectile->getSphere()->radius);

			if (collision.IsCollidingWithGround(projectilePositionRaylib, projectileRadius))
			{
				Vector3 correctedPosition = projectilePositionRaylib;
				collision.ResolveGroundCollision(correctedPosition, projectileRadius);
				currentProjectile->getBody()->setPosition(cyclone::Vector3{
					correctedPosition.x, correctedPosition.y, correctedPosition.z
				});
				currentProjectile->getBody()->setVelocity(0.0f, 0.0f, 0.0f);
				currentProjectile->getBody()->setAwake(false);
				++projectile;
				continue;
			}

			if (collision.IsSphereCollidingWithCube(
				projectilePositionRaylib, projectileRadius, cubePosition, cubeHalfSize))
			{
				const cyclone::Vector3 projectileVelocity = currentProjectile->getBody()->getVelocity();
				cubeVelocity.x += static_cast<float>(projectileVelocity.x) * 0.25f;
				cubeVelocity.y += static_cast<float>(projectileVelocity.y) * 0.25f;
				cubeVelocity.z += static_cast<float>(projectileVelocity.z) * 0.25f;
				projectile = projectiles.erase(projectile);
				continue;
			}

			++projectile;
		}

		const bool isFiring = input.isfirelive;

		if (isFiring )
		{
			if (shot.projectileKind == ProjectileKind::Heavy)
				projectiles.push_back(std::make_unique<HeavyProjectile>(shot));  // make unique is interdi 
			else
				projectiles.push_back(std::make_unique<StandardProjectile>(shot));  // make unique is interdi 

		}

		Vector3 velocity = toRaylib(shot.initialVelocity());

		//see move
		const Vector3 origine = { shot.origin.x, shot.origin.y, shot.origin.z };

		const float draw = 0.5;
		const float length = shot.speed * 0.4f;
		const Vector3 tip = {
		origine.x + shot.direction.x * length,
		origine.y + shot.direction.y * length,
		origine.z + shot.direction.z * length
		};
		const ::Vector3 launcherPos = toRaylib(shot.origin);
		ClearBackground(RAYWHITE);

		// drawing
		cam.update();

		BeginDrawing();

		ClearBackground(RAYWHITE);

		if (currentState == STATE_MENU) {
			menu.Update();

			if (IsKeyPressed(KEY_ENTER)) {
				if (menu.GetSelectedOption() == "Jouer") {
					currentState = STATE_GAME; 

		


				}
				else if (menu.GetSelectedOption() == "Quitter") {
					break;
				}
		}
		


		
		menu.Draw(screenWidth, screenHeight);
		// end the frame and get ready for the next one  (display frame, poll input, etc...)
		EndDrawing();
		
	}
			else if (currentState == STATE_GAME) {
				// Ici, on met la logique du jeu
				if (IsKeyPressed(KEY_ESCAPE)) {
					currentState = STATE_MENU; // Retour au menu
				}
				DisableCursor();
				BeginDrawing();
				cam.Begin();
				for (const auto& p : projectiles) p->draw(); // Draw the projectiles

		DrawSphere(launcherPos, shot.projectileKind == ProjectileKind::Heavy ? 0.36f : 0.28f, shot.projectileKind == ProjectileKind::Heavy ? DARKPURPLE : BLUE);
		DrawLine3D(launcherPos, tip, MAGENTA);
		DrawSphere(tip, 0.1f, MAGENTA);
				DrawPlane({ 0.0f, 0.0f, 0.0f }, { 20.0f, 20.0f }, GREEN);
				DrawGrid(10, 1.0f);

				DrawCube(cubePosition, 2.0f, 2.0f, 2.0f, RED);
			
				DrawCubeWires(cubePosition, 2.0f, 2.0f, 2.0f, MAROON);
				
				cam.End();

				DrawRectangle(10, 10, 320, 93, Fade(SKYBLUE, 0.5f));
				DrawRectangleLines(10, 10, 320, 93, BLUE);
				
				DrawText(TextFormat("Azimut    : %.1f deg", launcher.getYaw()), 10, 10, 20, DARKGRAY);
				DrawText(TextFormat("Elevation : %.1f deg", launcher.getPitch()), 10, 34, 20, DARKGRAY);
				DrawText(TextFormat("Vitesse   : %.1f m/s", launcher.getSpeed()), 10, 58, 20, DARKGRAY);
				EndDrawing();
			}
		}

	// destroy the window and cleanup the OpenGL context
	CloseWindow();
}




