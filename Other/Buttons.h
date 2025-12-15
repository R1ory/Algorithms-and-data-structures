#pragma once
#include "raylib.h"

struct Button {
    Rectangle bounds;
    Color defaultColor;
    Color hoveredColor;
    Color pressedColor;
    const char *text;
    float fontSize;
    Color textColor;
    bool isHovered;
    bool isPressed;
};

void DrawButton(Button &button);

bool UpdateButtonState(Button &button, Vector2 mousePosition);
