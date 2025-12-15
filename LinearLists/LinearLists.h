#pragma once
#include "raylib.h"
#include "../Other/Style.h"
#include <string>

struct NodeLinearList {
    NodeLinearList *next;
    int key;
};

void CreateLinearLists(int firstList[], int amountElementsFirst, int secondList[], int amountElementsSecond);

void DrawLists();

void DeleteLists();
