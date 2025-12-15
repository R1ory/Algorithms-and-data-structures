#include "raylib.h"
#include "Other/Style.h"
#include "Other/LeftMenuButtons.h"
#include "PathfindingWays/PathfindingWays.h"
#include "BinaryTree/BinaryTree.h"
#include "LinearLists/LinearLists.h"
#include "SortingArrays/SortingArrays.h"

int main() {
    InitWindow(1600, 900, "Window");
    SetTargetFPS(60);

    mainFont = LoadFont("../Fonts/MyFont.ttf");
    Menu currentMenu = Menu::LexicalAnalysis;

    std::ifstream inSortingArray("../SortingValues");
    int sizeArray = 0;
    int tempValue;
    while (inSortingArray >> tempValue) {
        sizeArray++;
    }
    int *array = new int[sizeArray];
    inSortingArray.close();
    inSortingArray.open("../SortingValues");
    for (int i = 0; inSortingArray >> tempValue; i++) {
        array[i] = tempValue;
        std::cout << tempValue << std::endl;
    }
    inSortingArray.close();
    SortArray(array, sizeArray);

    int firstLinearList[] = {23, 523, 2, -2, -63, 34, 6, 83, 1};
    int secondLinearList[] = {34, 6, 22, 33, 98, -23};
    CreateLinearLists(firstLinearList, sizeof(firstLinearList) / sizeof(firstLinearList[0]), secondLinearList,
                      sizeof(secondLinearList) / sizeof(secondLinearList[0]));

    CreateTree();

    CreateGraph();

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(backgroundColor);
        Vector2 mousePosition = GetMousePosition();

        DrawRectangleRec(leftMenu, leftMenuColor);
        DrawCenterText("Select a program:", 36, {150, 30}, textColor);

        Menu updatedMenu = DrawLeftMenuButtons(mousePosition);
        if (updatedMenu != Menu::None) {
            currentMenu = updatedMenu;
        }

        switch (currentMenu) {
            case Menu::LexicalAnalysis:
                DrawCenterText("None", 36, {950, 30}, textColor);
                break;
            case Menu::SortingArray:
                DrawCenterText("Sorting Array", 36, {950, 30}, textColor);
                DrawArrays();
                break;
            case Menu::LinearLists:
                DrawCenterText("Linear Lists", 36, {950, 30}, textColor);
                DrawLists();
                break;
            case Menu::BinarySearchTrees:
                DrawCenterText("Binary Search Trees", 36, {950, 30}, textColor);
                PrintTree();
                break;
            case Menu::PathfindingAlgorithm:
                DrawCenterText("Pathfinding Algorithm", 36, {950, 30}, textColor);
                DrawGraph();
                break;
            default:
                break;
        }

        EndDrawing();
    }

    CloseWindow();

    DeleteArrays();
    DeleteLists();
    DeleteTree();
    return 0;
}
