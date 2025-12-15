#pragma once
#include "raylib.h"
#include <cmath>

extern Rectangle leftMenu;
extern Color backgroundColor;
extern Color leftMenuColor;
extern Color textColor;
extern Font mainFont;

void DrawCenterText(const char *text, float fontSizeText, Vector2 position, Color color);

void DrawLineArrow(Vector2 startPosition, Vector2 endPosition, float thickness, Color color, float arrowSize,
                   int radiusCircle);
