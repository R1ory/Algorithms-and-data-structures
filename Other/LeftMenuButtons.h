#pragma once
#include "raylib.h"
#include "Buttons.h"
#include "MenuManager.h"

extern float fontSize;
extern Color hoveredColor;
extern Color pressedColor;

extern Button lexicalAnalysisButton;
extern Button sortingArraysButton;
extern Button linearListsButton;
extern Button binarySearchTreesButton;
extern Button pathfindingAlgorithmButton;

Menu DrawLeftMenuButtons(Vector2 mousePosition);
