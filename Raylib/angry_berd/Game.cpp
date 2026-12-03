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
#include "Block.h"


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

	SceneObjects<64> scene;

	if (!scene.createEntity<CubeEntity>())
		std::cout << "Scene is full\n";
	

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
		for (const auto& p : projectiles)
		{
			cyclone::RigidBody* body = p->getBody();
			body->integrate(deltaTime);

			const cyclone::real radius = p->getSphere()->radius;
			cyclone::Vector3 pos = body->getPosition();

			const bool overFloor = pos.x >= -10 && pos.x <= 10 &&
				pos.z >= -10 && pos.z <= 10;

			if (overFloor && pos.y < radius)
			{
				pos.y = radius;
				body->setPosition(pos);

				cyclone::Vector3 vel = body->getVelocity();
				if (vel.y < 0)
				{
					vel.y = -vel.y * static_cast<cyclone::real>(0.5);   // bounce
					if (vel.y < 0.5f) vel.y = 0;
					vel.x *= static_cast<cyclone::real>(0.9);           // friction
					vel.z *= static_cast<cyclone::real>(0.9);
					body->setVelocity(vel);
				}
			}

			body->calculateDerivedData();
			p->getSphere()->calculateInternals();   // keep the collider up to date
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

				scene.forEach([](EntityId, GameEntity& entity) { entity.draw(); });
				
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




