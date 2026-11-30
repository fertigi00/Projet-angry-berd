#include "pch.h"
#include "Game.h"
#include "test.h"
#include "InputController.h"
#include "Launcher.h"
#include "raylib.h"
#include "camera.h"

static bool MenuButton(Rectangle bounds, const char* label) {
	const Vector2 mouse = GetMousePosition();
	const bool hovered = CheckCollisionPointRec(mouse, bounds);
	DrawRectangleRec(bounds, hovered ? Color{ 70, 120, 180, 255 } : Color{ 45, 70, 105, 255 });
	DrawRectangleLinesEx(bounds, 2, hovered ? SKYBLUE : LIGHTGRAY);
	const int fontSize = 24;
	const int textWidth = MeasureText(label, fontSize);
	DrawText(label, static_cast<int>(bounds.x + (bounds.width - textWidth) * .5f),
		static_cast<int>(bounds.y + (bounds.height - fontSize) * .5f), fontSize, WHITE);
	return hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

static void DrawMenuTitle(const char* title, Color color = WHITE) {
	const int width = MeasureText(title, 42);
	DrawText(title, (GetScreenWidth() - width) / 2, 105, 42, color);
};
void Game::Run()
{
	/*test t;
	//t.tzesrt();*/
	InputController inputController;
	Launcher launcher;
	enum class Screen { MainMenu, Playing, Settings, Victory, Defeat };
	Screen screen = Screen::MainMenu;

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

	DisableCursor();                    // Limit cursor to relative movement inside the window

	SetTargetFPS(60);

	// game loop
	while (!WindowShouldClose())		// run the loop until the user presses ESCAPE or presses the Close button on the window
	{
		cam.update();

		BeginDrawing();

		ClearBackground(RAYWHITE);

		cam.Begin();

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

		// end the frame and get ready for the next one  (display frame, poll input, etc...)
		EndDrawing();
		if (screen == Screen::MainMenu) {
			DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Color{ 15, 20, 32, 245 });
			DrawMenuTitle("CAMPUS PATH ENGINE");
			DrawText("Menu principal", (GetScreenWidth() - MeasureText("Menu principal", 22)) / 2,
				165, 22, LIGHTGRAY);
			const int x = GetScreenWidth() / 2 - 150;
			if (MenuButton({ static_cast<float>(x), 225, 300, 58 }, "Jouer")) screen = Screen::Playing;
			if (MenuButton({ static_cast<float>(x), 300, 300, 58 }, "Parametres")) screen = Screen::Settings;
			if (MenuButton({ static_cast<float>(x), 375, 300, 58 }, "Quitter")) break;
			DrawText("Entree : jouer", 20, GetScreenHeight() - 35, 18, GRAY);
		}
		else if (screen == Screen::Settings) {
			DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Color{ 15, 20, 32, 245 });
			DrawMenuTitle("PARAMETRES");
			DrawText("Les parametres seront ajoutes ici.",
				(GetScreenWidth() - MeasureText("Les parametres seront ajoutes ici.", 22)) / 2,
				190, 22, LIGHTGRAY);
			if (MenuButton({ static_cast<float>(GetScreenWidth() / 2 - 150), 300, 300, 58 }, "Retour"))
				screen = Screen::MainMenu;
			DrawText("Echap : retour", 20, GetScreenHeight() - 35, 18, GRAY);
			}
	}

	// destroy the window and cleanup the OpenGL context
	CloseWindow();
}
