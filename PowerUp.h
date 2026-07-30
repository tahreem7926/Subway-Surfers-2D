#ifndef POWERUP_H
#define POWERUP_H

#include <SFML/Graphics.hpp>
#include <string>

using namespace std;
using namespace sf;

class Player;

class PowerUp {
protected:
    int lane;
    float position;
    bool active;
    float duration;
    Sprite sprite;
    Texture* texture;
    string powerUpType;

public:
    PowerUp(int lane, float position, float duration);
    virtual ~PowerUp() {}

    virtual void applyEffect(Player& player) = 0;
    virtual void removeEffect(Player& player) = 0;

    void updatePosition(float speed);
    bool isActive() const { return active; }
    void collect() { active = false; }
    int getLane() const { return lane; }
    float getPosition() const { return position; }
    float getDuration() const { return duration; }
    FloatRect getBounds() const;
    string getType() const { return powerUpType; }

    virtual void setTexture(Texture& tex);
    virtual void draw(RenderWindow& window);
};

class MagnetPower : public PowerUp {
public:
    MagnetPower(int lane, float position);
    void applyEffect(Player& player) override;
    void removeEffect(Player& player) override;
};

class JetpackPower : public PowerUp {
public:
    JetpackPower(int lane, float position);
    void applyEffect(Player& player) override;
    void removeEffect(Player& player) override;
};

class ShieldPower : public PowerUp {
public:
    ShieldPower(int lane, float position);
    void applyEffect(Player& player) override;
    void removeEffect(Player& player) override;
};

class DoubleCoinPower : public PowerUp {
private:
    Sprite secondCoinSprite;
public:
    DoubleCoinPower(int lane, float position);
    void applyEffect(Player& player) override;
    void removeEffect(Player& player) override;
    void setTexture(Texture& tex) override;
    void draw(RenderWindow& window) override;
};

class ScoreBoosterPower : public PowerUp {
public:
    ScoreBoosterPower(int lane, float position);
    void applyEffect(Player& player) override;
    void removeEffect(Player& player) override;
};

#endif
