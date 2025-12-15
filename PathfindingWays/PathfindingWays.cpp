#include "PathfindingWays.h"

void DrawArrowLineTmp(Vector2 startPosition, Vector2 endPosition, float thickness, Color color, float arrowSize,
                      int price);

int radiusNodeCircle = 15;
Node nodes[9];
int currentProcessNode;
int lastShortWay = 0;
int matrix[9][9] = {
    {0, 0, 0, 0, 0, 0, 1, 3, 24},
    {5, 0, 5, 0, 4, 0, 0, 3, 0},
    {0, 0, 0, 0, 0, 0, 2, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 6},
    {0, 0, 0, 0, 0, 9, 6, 0, 1},
    {0, 4, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 4, 1},
    {0, 0, 0, 0, 4, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0}
};

void CreateGraph() {
    Vector2 centerScreen = {950, 450};
    float radiusGeneralCircle = 325;
    double stepAngle = (static_cast<float>(360) / 9) * (PI / 180);
    for (int i = 0; i < 9; i++) {
        Vector2 nodePosition = {950 + radiusGeneralCircle, 450};
        double newX = centerScreen.x + (nodePosition.x - centerScreen.x) * cos(stepAngle * i) - (
                          nodePosition.y - centerScreen.y) * sin(stepAngle * i);
        double newY = centerScreen.y + (nodePosition.x - centerScreen.x) * sin(stepAngle * i) + (
                          nodePosition.y - centerScreen.y) * cos(stepAngle * i);
        nodePosition = {static_cast<float>(newX), static_cast<float>(newY)};
        nodes[i].isProcessed = false;
        nodes[i].parentIndex = -1;
        nodes[i].currentWeight = 999999;
        nodes[i].index = i;
        nodes[i].position = nodePosition;
    }
    ProcessShortWay();
}

void DrawGraph() {
    for (int i = 0; i < 9; i++) {
        DrawCircle(nodes[i].position.x, nodes[i].position.y, radiusNodeCircle, textColor);
        DrawCenterText(std::to_string(i + 1).c_str(), 24, nodes[i].position, backgroundColor);
        for (int j = 0; j < 9; j++) {
            if (matrix[i][j] != 0) {
                DrawArrowLineTmp(nodes[i].position, nodes[j].position, 2, textColor, 12, matrix[i][j]);
            }
        }
    }
    if (lastShortWay != 0) {
        std::string drawWeightValue = "Shortest path length: " + std::to_string(lastShortWay);
        DrawCenterText(drawWeightValue.c_str(), 24, {950, 864}, textColor);
    }
}

void Normalize(Vector2 &vector2) {
    float tempLength = sqrt(pow(vector2.x, 2) + pow(vector2.y, 2));
    vector2.x /= tempLength;
    vector2.y /= tempLength;
}

void DrawArrowLineTmp(Vector2 startPosition, Vector2 endPosition, float thickness, Color color, float arrowSize,
                      int price) {
    Vector2 direction = {endPosition.x - startPosition.x, endPosition.y - startPosition.y};
    Normalize(direction);
    startPosition.x += direction.x * radiusNodeCircle * 1.5f;
    startPosition.y += direction.y * radiusNodeCircle * 1.5f;
    endPosition.x -= direction.x * radiusNodeCircle * 1.5f;
    endPosition.y -= direction.y * radiusNodeCircle * 1.5f;
    Vector2 priceCirclePosition = {
        endPosition.x - direction.x * radiusNodeCircle * 2, endPosition.y - direction.y * radiusNodeCircle * 2
    };
    DrawLineEx(startPosition, endPosition, thickness, color);

    float angle = atan2f(direction.y, direction.x);

    // Рисуем две линии стрелки
    Vector2 arrowLeft = {
        endPosition.x - arrowSize * cosf(angle + PI / 6),
        endPosition.y - arrowSize * sinf(angle + PI / 6)
    };

    Vector2 arrowRight = {
        endPosition.x - arrowSize * cosf(angle - PI / 6),
        endPosition.y - arrowSize * sinf(angle - PI / 6)
    };

    DrawLineEx(endPosition, arrowLeft, thickness, color);
    DrawLineEx(endPosition, arrowRight, thickness, color);
    DrawCircle(priceCirclePosition.x, priceCirclePosition.y, 10, backgroundColor);
    DrawCenterText(std::to_string(price).c_str(), 18, priceCirclePosition, textColor);
}

void ProcessShortWay() {
    currentProcessNode = 1;
    int remainingNodes[9] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    remainingNodes[currentProcessNode] = -1;
    nodes[currentProcessNode].currentWeight = 0;
    while (true) {
        for (int i = 0; i < 9; i++) {
            if (i == currentProcessNode || matrix[currentProcessNode][i] == 0) {
                continue;
            }
            int tempNextWeight = nodes[currentProcessNode].currentWeight + matrix[currentProcessNode][i];
            if (tempNextWeight < nodes[i].currentWeight) {
                nodes[i].currentWeight = tempNextWeight;
                nodes[i].parentIndex = currentProcessNode;
            }
        }
        int tempWeight = 99999;
        for (int i = 0; i < 9; i++) {
            if (remainingNodes[i] != -1 && nodes[i].currentWeight < tempWeight) {
                tempWeight = nodes[i].currentWeight;
                currentProcessNode = i;
            }
        }
        if (tempWeight == 99999) {
            break;
        }
        remainingNodes[currentProcessNode] = -1;
    }
    lastShortWay = nodes[8].currentWeight;
}
