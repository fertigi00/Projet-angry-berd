#pragma once

//
//#include "raylib.h"
//
//#include <iostream>	// For debugging purposes
//#include <string>
//#include <vector>
//class Bouton
//{
//public:
//    Font font = GetFontDefault(); // Raylib default font
//    float fontSize = 32,
//        fontSpacing = 2.0f;
//    Color fontColor = RAYWHITE;
//    bool isRayFont = true;
//   std::string text = "Button";
//    Vector2 textSize = MeasureTextEx(font, text.c_str(), fontSize, fontSpacing),
//        oneCharSize = MeasureTextEx(font, "C", fontSize, fontSpacing);
//    bool isTxtRepos = false;
//    bool txtResizeBtn = true;
//    float btnWidth = (textSize.x + 3.5f * oneCharSize.x),
//        btnHeight = textSize.y * (float)(2.0f * (textSize.y / fontSize));
//    Vector2 btnPos = { 750, 100 };
//    Rectangle rect{ btnPos.x, btnPos.y, btnWidth, btnHeight },
//        originalRect = rect;
//    Vector2 textPos =
//    {
//        rect.x + (rect.width - textSize.x) / 2,
//        rect.y + (rect.height - textSize.y) / 2
//    };
//	Rectangle rectText{ textPos.x, textPos.y, textSize.x, textSize.y }, originalRectText = rectText;
//
//    Color btnHoverColor = GRAY,
//        btnPressedColor = DARKGRAY;
//
//    std::string imgPath; // Image path in secondary memory
//    Image img;
//
//    Texture2D btnIdle = LoadTextureFromImage(img);  // Image converted to texture, uploaded to GPU memory (VRAM)
//    Texture2D btnHover = btnIdle;
//    Texture2D btnPressed = btnIdle;
//    Texture2D* btnLive = &btnIdle;
//
//    Image textImg;
//    Texture2D textIdle = LoadTextureFromImage(textImg);
//    Texture2D textHover = textIdle;
//    Texture2D textPressed = textIdle;
//    Texture2D* textLive = &textIdle;
//
//    double shadowOffset = 0.05;
//    Rectangle shadow{ rect.x + 5,  rect.y + 5, btnWidth, btnHeight };
//    Color shadowColor = GRAY;
//    bool isShadow = false;
//
//     Bouton();
//     void draw();
//     int update();
//	 void setText(std::string newText);
//     void setFontSize(float fontSize);
//     void setFontSizeNoResize(float fontSize);
//     void setText(std::string text);
//     void setTextNoResize(std::string text);
//     void setTextPosition(float x, float y);
//     void setHoverColor(Color btnHoverColor);
//     void setPressedColor(Color btnPressedColor);
//     void setBtnPosition(float btnX, float btnY);
//     void setBtnSize(float btnWidth, float btnHeight);
//     void setShadowPos(float x, float y);
//     void setShadowSize(float width, float height);
//private:
//    void buildBtn();
//};
//