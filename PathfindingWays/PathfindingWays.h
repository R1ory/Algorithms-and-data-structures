#pragma once
#include "raylib.h"
#include <string>
#include <cmath>
#include "../Other/Style.h"

struct Node {
    bool isProcessed;
    int parentIndex;
    int currentWeight;
    int index;
    Vector2 position;
};

void DrawGraph();

void CreateGraph();

void Normalize(Vector2 &vector2);

void ProcessShortWay();
