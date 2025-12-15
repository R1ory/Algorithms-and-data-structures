#include "LinearLists.h"

NodeLinearList *rootFirst;
NodeLinearList *rootSecond;
NodeLinearList *rootFinal;

bool IsThereElement(NodeLinearList *root, int value);

void CreateLinearLists(int firstList[], int amountElementsFirst, int secondList[], int amountElementsSecond) {
    rootFirst = new NodeLinearList{nullptr, firstList[0]};
    NodeLinearList *currentNode = rootFirst;
    for (int i = 1; i < amountElementsFirst; i++) {
        currentNode->next = new NodeLinearList{nullptr, firstList[i]};
        currentNode = currentNode->next;
    }
    rootSecond = new NodeLinearList{nullptr, secondList[0]};
    currentNode = rootSecond;
    for (int i = 1; i < amountElementsSecond; i++) {
        currentNode->next = new NodeLinearList{nullptr, secondList[i]};
        currentNode = currentNode->next;
    }
    bool isFirstInitializeLastList = true;
    NodeLinearList *currentFinalNode;
    currentNode = rootFirst;
    while (currentNode != nullptr) {
        if (IsThereElement(rootSecond, currentNode->key)) {
            if (isFirstInitializeLastList) {
                isFirstInitializeLastList = false;
                rootFinal = new NodeLinearList{nullptr, currentNode->key};
                currentFinalNode = rootFinal;
            } else {
                currentFinalNode->next = new NodeLinearList{nullptr, currentNode->key};
                currentFinalNode = currentFinalNode->next;
            }
        }
        currentNode = currentNode->next;
    }
}

void DrawLists() {
    Vector2 previousPosition{-1, -1};
    int radiusCircle = 15;
    Vector2 distanceBetweenNodes{100, 200};
    int startXPosition = distanceBetweenNodes.x + 300;
    NodeLinearList *currentNode = rootFirst;
    int counter = 0;
    while (currentNode != nullptr) {
        Vector2 position{startXPosition + distanceBetweenNodes.x * counter, 450 - distanceBetweenNodes.y};
        DrawCircle(position.x, position.y, radiusCircle, textColor);
        DrawCenterText(std::to_string(currentNode->key).c_str(), 18, position, backgroundColor);
        if (previousPosition.x >= 0) {
            DrawLineArrow(previousPosition, position, 2, textColor, 12, radiusCircle);
        }
        previousPosition = position;
        counter++;
        currentNode = currentNode->next;
    }
    previousPosition = {-1, -1};
    currentNode = rootSecond;
    counter = 0;
    while (currentNode != nullptr) {
        Vector2 position{startXPosition + distanceBetweenNodes.x * counter, 450};
        DrawCircle(position.x, position.y, radiusCircle, textColor);
        DrawCenterText(std::to_string(currentNode->key).c_str(), 18, position, backgroundColor);
        if (previousPosition.x >= 0) {
            DrawLineArrow(previousPosition, position, 2, textColor, 12, radiusCircle);
        }
        previousPosition = position;
        counter++;
        currentNode = currentNode->next;
    }
    previousPosition = {-1, -1};
    currentNode = rootFinal;
    counter = 0;
    while (currentNode != nullptr) {
        Vector2 position{startXPosition + distanceBetweenNodes.x * counter, 450 + distanceBetweenNodes.y};
        DrawCircle(position.x, position.y, radiusCircle, textColor);
        DrawCenterText(std::to_string(currentNode->key).c_str(), 18, position, backgroundColor);
        if (previousPosition.x >= 0) {
            DrawLineArrow(previousPosition, position, 2, textColor, 12, radiusCircle);
        }
        previousPosition = position;
        counter++;
        currentNode = currentNode->next;
    }
    DrawTextEx(mainFont, "First list:", {static_cast<float>(startXPosition), 450 - distanceBetweenNodes.y - 72}, 24, 2,
               textColor);
    DrawTextEx(mainFont, "Second list:", {static_cast<float>(startXPosition), 450 - 72}, 24, 2, textColor);
    DrawTextEx(mainFont, "Final list:", {static_cast<float>(startXPosition), 450 + distanceBetweenNodes.y - 72},
               24, 2, textColor);
}

void DeleteList(NodeLinearList *root) {
    if (root != nullptr) {
        DeleteList(root->next);
        delete root;
    }
}

void DeleteLists() {
    DeleteList(rootFirst);
    DeleteList(rootSecond);
    DeleteList(rootFinal);
}

bool IsThereElement(NodeLinearList *root, int value) {
    bool isThere = false;
    NodeLinearList *currentNode = root;
    while (root != nullptr) {
        if (root->key == value) {
            isThere = true;
            break;
        }
        root = root->next;
    }
    return isThere;
}
