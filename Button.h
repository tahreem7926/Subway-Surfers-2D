#ifndef BUTTON_H
#define BUTTON_H

#include <SFML/Graphics.hpp>
#include <string>

using namespace std;
using namespace sf;

class Button {
private:
    RectangleShape shape;
    Text text;
    Color normalColor;
    Color hoverColor;
    Color activeColor;
    bool isHovered;
    bool isActive;
    float scale;

public:
    Button(float x, float y, float width, float height, const string& label, const Font& font);

    void setColors(const Color& normal, const Color& hover, const Color& active);
    void update(Vector2f mousePos);
    void draw(RenderWindow& window);
    bool isClicked(Vector2f mousePos) const;
    bool getIsHovered() const { return isHovered; }
    FloatRect getBounds() const { return shape.getGlobalBounds(); }
};

#endif
