#include "SortingArrays.h"

int *SortBubble(int array[]);

int *SortInsert(int array[]);

std::chrono::duration<double, std::milli> bubble_ms;
std::chrono::duration<double, std::milli> insert_ms;

int *startArray;
int sizeArray;
int *bubbleArray;
int *insertArray;

void SortArray(int array[], int arraySize) {
    sizeArray = arraySize;
    startArray = array;
    bubbleArray = new int[arraySize];
    insertArray = new int[arraySize];
    for (int i = 0; i < arraySize; i++) {
        bubbleArray[i] = array[i];
        insertArray[i] = array[i];
    }
    SortBubble(bubbleArray);
    SortInsert(insertArray);
}

void DrawArrays() {
    Vector2 previousPosition{-1, -1};
    Vector2 distanceBetweenNodes{100, 200};
    int radiusCircle = 15;
    int startXPosition = distanceBetweenNodes.x + 300;
    for (int i = 0; i < sizeArray; i++) {
        Vector2 newPosition{startXPosition + i * distanceBetweenNodes.x, 450 - distanceBetweenNodes.y};
        DrawCircle(newPosition.x, newPosition.y, radiusCircle, textColor);
        if (previousPosition.x > 0 && previousPosition.y > 0) {
            DrawLineArrow(previousPosition, newPosition, 2, textColor, 12, radiusCircle);
        }
        previousPosition = newPosition;
        DrawCenterText(std::to_string(startArray[i]).c_str(), 18, newPosition, backgroundColor);
    }
    previousPosition = {-1, -1};
    for (int i = 0; i < sizeArray; i++) {
        Vector2 newPosition{startXPosition + i * distanceBetweenNodes.x, 450};
        DrawCircle(newPosition.x, newPosition.y, radiusCircle, textColor);
        if (previousPosition.x > 0 && previousPosition.y > 0) {
            DrawLineArrow(previousPosition, newPosition, 2, textColor, 12, radiusCircle);
        }
        previousPosition = newPosition;
        DrawCenterText(std::to_string(bubbleArray[i]).c_str(), 18, newPosition, backgroundColor);
    }
    previousPosition = {-1, -1};
    for (int i = 0; i < sizeArray; i++) {
        Vector2 newPosition{startXPosition + i * distanceBetweenNodes.x, 450 + distanceBetweenNodes.y};
        DrawCircle(newPosition.x, newPosition.y, radiusCircle, textColor);
        if (previousPosition.x > 0 && previousPosition.y > 0) {
            DrawLineArrow(previousPosition, newPosition, 2, textColor, 12, radiusCircle);
        }
        previousPosition = newPosition;
        DrawCenterText(std::to_string(insertArray[i]).c_str(), 18, newPosition, backgroundColor);
    }
    DrawTextEx(mainFont, "Start array:", {static_cast<float>(startXPosition), 450 - distanceBetweenNodes.y - 72}, 24, 2,
               textColor);
    DrawTextEx(mainFont, "After bubble sort:", {static_cast<float>(startXPosition), 450 - 72}, 24, 2, textColor);
    DrawTextEx(mainFont, "After insert sort:", {static_cast<float>(startXPosition), 450 + distanceBetweenNodes.y - 72},
               24, 2, textColor);

    DrawCenterText(("Bubble duration: " + std::to_string(bubble_ms.count()) + " ms").c_str(), 24, {733, 800},
                   textColor);
    DrawCenterText(("Insert duration: " + std::to_string(insert_ms.count()) + " ms").c_str(), 24, {1167, 800},
                   textColor);
}

int *SortBubble(int array[]) {
    auto startTime = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < sizeArray; i++) {
        for (int j = 0; j < sizeArray - 1; j++) {
            if (array[j] < array[j + 1]) {
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
    auto endTime = std::chrono::high_resolution_clock::now();
    bubble_ms = endTime - startTime;
    return array;
}

int *SortInsert(int array[]) {
    auto startTime = std::chrono::high_resolution_clock::now();
    for (int i = 1; i < sizeArray; i++) {
        int newIndex = i;
        for (int j = 0; j < i; j++) {
            if (array[j] < array[i]) {
                newIndex = j;
                break;
            }
        }
        int temp = array[i];
        for (int k = i; k > newIndex; k--) {
            array[k] = array[k - 1];
        }
        array[newIndex] = temp;
    }
    auto endTime = std::chrono::high_resolution_clock::now();
    insert_ms = endTime - startTime;
    return array;
}

void DeleteArrays() {
    delete[] startArray;
    startArray = nullptr;
    delete[] bubbleArray;
    bubbleArray = nullptr;
    delete[] insertArray;
    insertArray = nullptr;
}
