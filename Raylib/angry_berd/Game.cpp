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
#include "LevelBuilder.h"
#include "TrajectoryPredictor.h"
#include "DamageSystem.h"
#include "Colision.h"
#include "Block.h"

// :)
void Game::Run()
{
	InputController inputController;
	Launcher launcher;
	GameState currentState = STATE_MENU;
	Menu menu({ "Jouer", "Options", "Quitter" });
	const int screenWidth = 800;
	const int screenHeight = 450;

	std::vector<std::unique_ptr<Projectile>> projectiles;
	Colision collision;

	SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);
	InitWindow(screenWidth, screenHeight, "Andry bird - 3d camera free");

	cameraManager cam({ 0,0,0 }, 10.0f);

	// ---- create the level (once, before the loop) ----
	PhysicsWorld world;          // declared first: must outlive the blocks
	SceneObjects<64> scene;

	if (!LevelBuilder::buildPillarCube(scene, world))
		std::cout << "Level could not be built\n";

	// >>> NEW: destructible cage <<<
	DamageSystem damage(3.0f);
	damage.setOnBreak([] { TraceLog(LOG_INFO, "cage broke"); });   // put your break sound here
	world.addListener(&damage);

	if (!LevelBuilder::buildCage(scene, world, damage))
		std::cout << "Cage could not be built\n";
	auto resetLevel = [&]()
		{
			projectiles.clear();
			damage.reset();
			LevelBuilder::buildPillarCube(scene, world);   // clears the scene first
			LevelBuilder::buildCage(scene, world, damage);
		};

	SetTargetFPS(60);
	SetExitKey(KEY_NULL);        // ESC returns to the menu

	while (!WindowShouldClose())
	{
		const float deltaTime = GetFrameTime();
		const LauncherInput input = inputController.capture();

		launcher.aim(input, deltaTime);
		const ShotSettings shot = launcher.shotSettings();

		cam.update();

		BeginDrawing();
		ClearBackground(RAYWHITE);

		if (currentState == STATE_MENU)
		{
			menu.Update();

			if (IsKeyPressed(KEY_ENTER))
			{
				if (menu.GetSelectedOption() == "Jouer")
				{
					resetLevel();
					currentState = STATE_GAME;
					DisableCursor();
				}
				else if (menu.GetSelectedOption() == "Quitter")
				{
					EndDrawing();
					break;
				}
			}

			menu.Draw(screenWidth, screenHeight);
		}
		else
		{
			if (IsKeyPressed(KEY_ESCAPE))
			{
				currentState = STATE_MENU;
				EnableCursor();
			}

			// ---- shoot ----
			if (input.isfirelive)
			{
				if (shot.projectileKind == ProjectileKind::Heavy)
					projectiles.push_back(std::make_unique<HeavyProjectile>(shot));
				else
					projectiles.push_back(std::make_unique<StandardProjectile>(shot));
			}

			// ---- physics, one fixed step ----
			world.step(projectiles, static_cast<cyclone::real>(1.0 / 60.0));
			damage.flush(scene);
			// ---- 3D drawing ----
			const ::Vector3 launcherPos = toRaylib(shot.origin);
			const float length = shot.speed * 0.4f;
			const ::Vector3 tip = toRaylib(shot.origin
				+ shot.direction * static_cast<cyclone::real>(length));
			const bool heavy = shot.projectileKind == ProjectileKind::Heavy;

			cam.Begin();

			DrawPlane({ 0.0f, 0.0f, 0.0f }, { 20.0f, 20.0f }, GREEN);
			DrawGrid(10, 1.0f);


			for (const auto& p : projectiles) p->draw();
			scene.forEach([](EntityId, GameEntity& entity) { entity.draw(); });

			DrawSphere(launcherPos, heavy ? 0.36f : 0.28f, heavy ? DARKPURPLE : BLUE);
			DrawLine3D(launcherPos, tip, MAGENTA);
			DrawSphere(tip, 0.1f, MAGENTA);

			cam.End();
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

			// ---- text ----
			DrawRectangle(10, 10, 320, 93, Fade(SKYBLUE, 0.5f));
			DrawRectangleLines(10, 10, 320, 93, BLUE);
			DrawText(TextFormat("Azimut    : %.1f deg", launcher.getYaw()), 10, 10, 20, DARKGRAY);
			DrawText(TextFormat("Elevation : %.1f deg", launcher.getPitch()), 10, 34, 20, DARKGRAY);
			DrawText(TextFormat("Vitesse   : %.1f m/s", launcher.getSpeed()), 10, 58, 20, DARKGRAY);
		}

		EndDrawing();
	}

	CloseWindow();
}