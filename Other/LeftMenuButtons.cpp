#include "LeftMenuButtons.h"
#include "Style.h"

float fontSize = 24;
Color hoveredColor = {20, 16, 59, 255};
Color pressedColor = {27, 24, 59, 255};

Button lexicalAnalysisButton = {
    {0, 100, 300, 160},
    leftMenuColor,
    hoveredColor,
    pressedColor,
    "None",
    fontSize,
    textColor,
    false,
    false,
};

Button sortingArraysButton = {
    {0, 260, 300, 160},
    leftMenuColor,
    hoveredColor,
    pressedColor,
    "Sorting Arrays",
    fontSize,
    textColor,
    false,
    false,
};

Button linearListsButton = {
    {0, 420, 300, 160},
    leftMenuColor,
    hoveredColor,
    pressedColor,
    "Linear Lists",
    fontSize,
    textColor,
    false,
    false,
};

Button binarySearchTreesButton = {
    {0, 580, 300, 160},
    leftMenuColor,
    hoveredColor,
    pressedColor,
    "Binary Search Trees",
    fontSize,
    textColor,
    false,
    false,
};

Button pathfindingAlgorithmButton = {
    {0, 740, 300, 160},
    leftMenuColor,
    hoveredColor,
    pressedColor,
    "Pathfinding Algorithm",
    fontSize,
    textColor,
    false,
    false,
};

Menu DrawLeftMenuButtons(Vector2 mousePosition) {
    Menu openMenu = Menu::None;
    openMenu = UpdateButtonState(lexicalAnalysisButton, mousePosition) ? Menu::LexicalAnalysis : openMenu;
    openMenu = UpdateButtonState(sortingArraysButton, mousePosition) ? Menu::SortingArray : openMenu;
    openMenu = UpdateButtonState(linearListsButton, mousePosition) ? Menu::LinearLists : openMenu;
    openMenu = UpdateButtonState(binarySearchTreesButton, mousePosition) ? Menu::BinarySearchTrees : openMenu;
    openMenu = UpdateButtonState(pathfindingAlgorithmButton, mousePosition) ? Menu::PathfindingAlgorithm : openMenu;

    DrawButton(lexicalAnalysisButton);
    DrawButton(sortingArraysButton);
    DrawButton(linearListsButton);
    DrawButton(binarySearchTreesButton);
    DrawButton(pathfindingAlgorithmButton);

    return openMenu;
}
