#include "pch.h"
#include "Game.h"
#include "test.h"
#include "InputController.h"
#include "Launcher.h"
#include "raylib.h"
#include "camera.h"
#include "raylibconvert.h"
#include "SceneObjects.h"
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
	const int maxAmmunition = 5;

	std::vector<std::unique_ptr<Projectile>> projectiles;
	Colision collision;

	SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);
	InitWindow(screenWidth, screenHeight, "Andry bird - 3d camera free");

	cameraManager cam({ 0,0,0 }, 10.0f);

	// ---- create the level (once, before the loop) ----
	PhysicsWorld world;          // declared first: must outlive the blocks
	SceneObjects<64> scene;
	int ammunition = maxAmmunition;

	// >>> NEW: destructible cage <<<
	DamageSystem damage(3.0f);
	damage.setOnBreak([] { TraceLog(LOG_INFO, "cage broke"); });   // put your break sound here
	world.addListener(&damage);

	DamageSystem cubeDamage(3.0f);
	cubeDamage.setOnBreak([&currentState] { currentState = STATE_VICTORY; });
	world.addListener(&cubeDamage);

	if (!LevelBuilder::buildPillarCube(scene, world, &cubeDamage))
		std::cout << "Level could not be built\n";

	if (!LevelBuilder::buildCage(scene, world, damage))
		std::cout << "Cage could not be built\n";
	auto resetLevel = [&]()
		{
			projectiles.clear();
			damage.reset();
			cubeDamage.reset();
			ammunition = maxAmmunition;
			LevelBuilder::buildPillarCube(scene, world, &cubeDamage);   // clears the scene first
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

		cam.update();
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
		else if (currentState == STATE_GAME)
		{
			if (IsKeyPressed(KEY_ESCAPE))
			{
				currentState = STATE_MENU;
				EnableCursor();
			}

			// ---- shoot ----
			if (input.isfirelive)
			{
				if (ammunition > 0)
				{
					if (shot.projectileKind == ProjectileKind::Heavy)
						projectiles.push_back(std::make_unique<HeavyProjectile>(shot));
					else
						projectiles.push_back(std::make_unique<StandardProjectile>(shot));

					--ammunition;
				}
			}

			// ---- physics, one fixed step ----
			world.step(projectiles, static_cast<cyclone::real>(1.0 / 60.0));
			damage.flush(scene);
			cubeDamage.flush(scene);

			if (currentState == STATE_GAME && ammunition == 0)
			{
				bool lastShotStopped = projectiles.empty();

				if (!projectiles.empty())
				{
					const cyclone::Vector3 lastShotVelocity =
						projectiles.back()->getBody()->getVelocity();
					lastShotStopped = lastShotVelocity.squareMagnitude() <=
						static_cast<cyclone::real>(0.01);
				}

				if (lastShotStopped)
					currentState = STATE_DEFEAT;
			}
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

			// ---- text ----
			DrawRectangle(10, 10, 320, 93, Fade(SKYBLUE, 0.5f));
			DrawRectangleLines(10, 10, 320, 93, BLUE);
			DrawText(TextFormat("Azimut    : %.1f deg", launcher.getYaw()), 10, 10, 20, DARKGRAY);
			DrawText(TextFormat("Elevation : %.1f deg", launcher.getPitch()), 10, 34, 20, DARKGRAY);
			DrawText(TextFormat("Vitesse   : %.1f m/s", launcher.getSpeed()), 10, 58, 20, DARKGRAY);
			DrawText(TextFormat("Munitions : %d", ammunition), 10, 82, 20, DARKGRAY);
		}
		else
		{
			const char* title = currentState == STATE_VICTORY ? "VICTOIRE !" : "DEFAITE";
			const Color titleColor = currentState == STATE_VICTORY ? GREEN : RED;
			DrawText(title, screenWidth / 2 - MeasureText(title, 40) / 2, 150, 40, titleColor);
			DrawText("Appuyez sur ENTREE pour revenir au menu", 190, 220, 20, DARKGRAY);

			if (IsKeyPressed(KEY_ENTER))
			{
				currentState = STATE_MENU;
				EnableCursor();
			}
		}

		EndDrawing();
	}

	CloseWindow();
}