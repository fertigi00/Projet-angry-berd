#include "pch.h"
#include "Game.h"
#include "test.h"
#include "InputController.h"
#include "Launcher.h"
#include "raylib.h"
#include "camera.h"
#include "Menus.h"


void Game::Run()
{
	/*test t;
	//t.tzesrt();*/
	InputController inputController;
	Launcher launcher;
	GameState currentState = STATE_MENU;
	Menu menu({ "Jouer", "Options", "Quitter" });
	const int screenWidth = 800;
	const int screenHeight = 450;
	// Inside your game loop:
	float deltaTime = GetFrameTime();

	LauncherInput input = inputController.capture();

	launcher.aim(input, deltaTime);

	// Get firing information
	ShotSettings shot = launcher.shotSettings();



	// Tell the window to use vsync and work on high DPI displays
	SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);

	// Create the window and OpenGL context
	InitWindow(screenWidth, screenHeight, "raylib [core] example - 3d camera free");

	cameraManager cam({ 0,0,0 }, 10.0f);

	Vector3 cubePosition = { 0.0f, 0.0f, 0.0f };
	

                  // Limit cursor to relative movement inside the window

	SetTargetFPS(60);

	// game loop
	while (!WindowShouldClose())		// run the loop until the user presses ESCAPE or presses the Close button on the window
	{
	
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

				DrawPlane({ 0.0f, 0.0f, 0.0f }, { 20.0f, 20.0f }, GREEN);
				DrawGrid(10, 1.0f);

				DrawCube(cubePosition, 2.0f, 2.0f, 2.0f, RED);
			
				DrawCubeWires(cubePosition, 2.0f, 2.0f, 2.0f, MAROON);
				
				cam.End();

				DrawRectangle(10, 10, 320, 93, Fade(SKYBLUE, 0.5f));
				DrawRectangleLines(10, 10, 320, 93, BLUE);
				DrawText("Free camera default controls:", 20, 20, 10, BLACK);
				DrawText("- Mouse Wheel to Zoom in-out", 40, 40, 10, DARKGRAY);
				DrawText("- Mouse Wheel Pressed to Pan", 40, 60, 10, DARKGRAY);
				DrawText("- Z to zoom to (0, 0, 0)", 40, 80, 10, DARKGRAY);
				EndDrawing();
			}
		}

	// destroy the window and cleanup the OpenGL context
	CloseWindow();
}
