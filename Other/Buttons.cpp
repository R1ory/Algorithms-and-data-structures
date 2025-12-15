#include "Buttons.h"
#include "Style.h"

void DrawButton(Button &button) {
    if (button.isPressed) {
        DrawRectangle(button.bounds.x, button.bounds.y, button.bounds.width, button.bounds.height, button.pressedColor);
    } else if (button.isHovered) {
        DrawRectangle(button.bounds.x, button.bounds.y, button.bounds.width, button.bounds.height, button.hoveredColor);
    } else {
        DrawRectangle(button.bounds.x, button.bounds.y, button.bounds.width, button.bounds.height, button.defaultColor);
    }
    Vector2 textWidth = MeasureTextEx(mainFont, button.text, button.fontSize, 2);
    Vector2 textPosition = {
        button.bounds.x + (button.bounds.width - textWidth.x) / 2,
        button.bounds.y + (button.bounds.height - button.fontSize) / 2
    };
    DrawTextEx(mainFont, button.text, textPosition, button.fontSize, 2, button.textColor);
}

bool UpdateButtonState(Button &button, Vector2 mousePosition) {
    button.isHovered = CheckCollisionPointRec(mousePosition, button.bounds);
    if (button.isHovered && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        button.isPressed = true;
    } else {
        button.isPressed = false;
    }
    return button.isPressed;
}
