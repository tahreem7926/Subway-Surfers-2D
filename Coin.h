#ifndef COIN_H
#define COIN_H
#include <SFML/Graphics.hpp>

using namespace std;
using namespace sf;

class Coin {
private:
    int lane;
    float position;
    bool active;
    bool isMagnetized;
    float laneOffset;
    float rotationAngle;

    Sprite sprite;
    Texture* texture;

public:
    Coin(int lane, float position);
    ~Coin() {}

    void updatePosition(float speed);
    void update(float deltaTime);
    bool isActive() const { return active; }
    void collect() { active = false; }
    int getLane() const { return lane; }
    float getPosition() const { return position; }
    FloatRect getBounds() const;
    void attractTowards(float targetX, float targetY, float speed);
    void setMagnetized(bool magnetized) { isMagnetized = magnetized; }
    bool getMagnetized() const { return isMagnetized; }
    void setLaneOffset(float offset) { laneOffset = offset; }
    void setTexture(Texture& tex);
    void draw(RenderWindow& window);

};
#endif