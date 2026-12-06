#pragma once
#include "raylib.h"
#include <vector>
#include <string>
enum GameState {
    STATE_MENU,
    STATE_GAME,
    STATE_VICTORY,
    STATE_DEFEAT
};
class Menu {
private:
    std::vector<std::string> options;
    int selectedIndex;
    Font font;
    Color normalColor;
    Color selectedColor;

public:
    Menu(const std::vector<std::string>& opts);

    void Update();
    void Draw(int screenWidth, int screenHeight);

    int GetSelectedIndex() const;
    std::string GetSelectedOption() const;
};