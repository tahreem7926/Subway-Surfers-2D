#include "Button.h"

Button::Button(float x, float y, float width, float height, const string& label, const Font& font)
    : isHovered(false), isActive(false), scale(1.0f) {
    shape.setSize(Vector2f(width, height));
    shape.setPosition(x, y);
    shape.setFillColor(Color(50, 50, 50));
    shape.setOutlineThickness(2.0f);
    shape.setOutlineColor(Color(100, 100, 100));

    text.setFont(font);
    text.setString(label);
    text.setCharacterSize(24);
    text.setFillColor(Color::White);

    float textX = x + (width - text.getLocalBounds().width) / 2.0f;
    float textY = y + (height - text.getLocalBounds().height) / 2.0f - 5.0f;
    text.setPosition(textX, textY);

    normalColor = Color(50, 50, 50);
    hoverColor = Color(100, 100, 150);
    activeColor = Color(150, 200, 255);
}

void Button::setColors(const Color& normal, const Color& hover, const Color& active) {
    normalColor = normal;
    hoverColor = hover;
    activeColor = active;
    shape.setFillColor(normalColor);
}

void Button::update(Vector2f mousePos) {
    isHovered = shape.getGlobalBounds().contains(mousePos);

    if (isHovered) {
        shape.setFillColor(hoverColor);
        shape.setOutlineThickness(3.0f);
    } else {
        shape.setFillColor(normalColor);
        shape.setOutlineThickness(2.0f);
    }
}

void Button::draw(RenderWindow& window) {
    window.draw(shape);
    window.draw(text);
}

bool Button::isClicked(Vector2f mousePos) const {
    return shape.getGlobalBounds().contains(mousePos);
}
