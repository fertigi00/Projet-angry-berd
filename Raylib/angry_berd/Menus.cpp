#include "pch.h"
#include "Menus.h"

// Constructeur


Menu::Menu(const std::vector<std::string>& opts)
    : options(opts), selectedIndex(0),
    normalColor(RAYWHITE), selectedColor(YELLOW) {
    font = GetFontDefault();
}

// Mise à jour du menu
void Menu::Update() {
    if (IsKeyPressed(KEY_DOWN)) {
        selectedIndex++;
        if (selectedIndex >= (int)options.size()) selectedIndex = 0;
    }
    if (IsKeyPressed(KEY_UP)) {
        selectedIndex--;
        if (selectedIndex < 0) selectedIndex = (int)options.size() - 1;
    }
}

// Affichage du menu
void Menu::Draw(int screenWidth, int screenHeight) {
    int spacing = 40;
    for (int i = 0; i < (int)options.size(); i++) {
        Color color = (i == selectedIndex) ? selectedColor : normalColor;
        Vector2 textSize = MeasureTextEx(font, options[i].c_str(), 30, 1);
        Vector2 pos = {
            (float)(screenWidth / 2 - textSize.x / 2),
            (float)(screenHeight / 2 + i * spacing)
        };
        DrawTextEx(font, options[i].c_str(), pos, 30, 1, color);
    }
}

// Récupérer l'index sélectionné
int Menu::GetSelectedIndex() const {
    return selectedIndex;
}

// Récupérer le texte de l'option sélectionnée
std::string Menu::GetSelectedOption() const {
    return options[selectedIndex];
}