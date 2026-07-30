#ifndef UI_UTILS_H
#define UI_UTILS_H

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

using namespace std;
using namespace sf;

class UIUtils {
public:
    static void drawPanel(RenderWindow& window, float x, float y, float width, float height, const Color& bgColor, const Color& borderColor, float borderThickness);
    static Text createAnimatedText(const Font& font, const string& str, int size, const Color& color, float x, float y);
    static void drawLabel(RenderWindow& window, const Font& font, const string& label, float x, float y, int size, const Color& textColor, const Color& bgColor);
    static void drawStars(RenderWindow& window, const Font& font, float x, float y, int starCount);
};

#endif
