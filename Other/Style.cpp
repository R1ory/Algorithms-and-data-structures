#include "Style.h"

Rectangle leftMenu = {0, 0, 300, 900};
Color backgroundColor = {10, 8, 31, 255};
Color leftMenuColor = {16, 13, 48, 255};
Color textColor = {153, 147, 217, 255};
Font mainFont;

void DrawCenterText(const char *text, float fontSizeText, Vector2 position, Color color) {
    Vector2 widthHeaderText = MeasureTextEx(mainFont, text, fontSizeText, 2);
    Vector2 headerTextPosition = {position.x - widthHeaderText.x / 2, position.y - fontSizeText / 2};
    DrawTextEx(mainFont, text, headerTextPosition, fontSizeText, 2, color);
}

void NormalizeVector2(Vector2 &vector2) {
    float tempLength = sqrt(pow(vector2.x, 2) + pow(vector2.y, 2));
    vector2.x /= tempLength;
    vector2.y /= tempLength;
}

void DrawLineArrow(Vector2 startPosition, Vector2 endPosition, float thickness, Color color, float arrowSize,
                   int radiusCircle) {
    Vector2 direction = {endPosition.x - startPosition.x, endPosition.y - startPosition.y};
    NormalizeVector2(direction);
    startPosition.x += direction.x * radiusCircle * 1.5f;
    startPosition.y += direction.y * radiusCircle * 1.5f;
    endPosition.x -= direction.x * radiusCircle * 1.5f;
    endPosition.y -= direction.y * radiusCircle * 1.5f;
    DrawLineEx(startPosition, endPosition, thickness, color);

    float angle = atan2f(direction.y, direction.x);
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
}
