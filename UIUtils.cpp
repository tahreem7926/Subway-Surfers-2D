#include "UIUtils.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <cmath>

using namespace std;
using namespace sf;

void UIUtils::drawPanel(RenderWindow& window, float x, float y, float width, float height,
	const Color& bgColor, const Color& borderColor, float borderThickness) {
	RectangleShape panel(Vector2f(width, height));
	panel.setPosition(x, y);
	panel.setFillColor(bgColor);
	panel.setOutlineThickness(borderThickness);
	panel.setOutlineColor(borderColor);
	window.draw(panel);
}

Text UIUtils::createAnimatedText(const Font& font, const string& str, int size,
	const Color& color, float x, float y) {
	Text text;
	text.setFont(font);
	text.setString(str);
	text.setCharacterSize(size);
	text.setFillColor(color);
	
	FloatRect bounds = text.getLocalBounds();
	text.setOrigin(bounds.width / 2.0f, bounds.height / 2.0f);
	text.setPosition(x, y);
	return text;
}

void UIUtils::drawLabel(RenderWindow& window, const Font& font, const string& label,
	float x, float y, int size, const Color& textColor, const Color& bgColor) {
	Text text;
	text.setFont(font);
	text.setString(label);
	text.setCharacterSize(size);
	text.setFillColor(textColor);
	FloatRect textBounds = text.getLocalBounds();
	RectangleShape background(Vector2f(textBounds.width + 20.0f, textBounds.height + 20.0f));
	background.setFillColor(bgColor);
	background.setPosition(x - 10.0f, y - 10.0f);
	window.draw(background);
	text.setPosition(x, y);
	window.draw(text);
}

void UIUtils::drawStars(RenderWindow& window, const Font& font, float x, float y, int starCount) {
	Text stars;
	stars.setFont(font);
	stars.setCharacterSize(24);
	stars.setFillColor(Color::Yellow);
	string starString;
	for (int i = 0; i < starCount; ++i) starString += '*';
	stars.setString(starString);
	stars.setPosition(x, y);
	window.draw(stars);
}

