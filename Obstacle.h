#ifndef OBSTACLE_H
#define OBSTACLE_H

#include <SFML/Graphics.hpp>
#include <string>

using namespace std;
using namespace sf;

class Obstacle {
protected:
    int lane;
    float position;
    bool active;
    Sprite sprite;
    Texture* texture;
    string obstacleType;
public:
    Obstacle(int lane, float position);
    virtual ~Obstacle() {}

    virtual void updatePosition(float speed);
    virtual void draw(RenderWindow& window) = 0;
    virtual string getCollisionType(bool isJumping, bool isSliding) const = 0;
    
    bool isActive() const { return active; }
    void deactivate() { active = false; }
    int getLane() const { return lane; }
    float getPosition() const { return position; }
    string getType() const { return obstacleType; }
    FloatRect getBounds() const;
    virtual void setTexture(Texture& tex);
};

// Abstract class for obstacles that CANNOT be jumped over
class NonJumpableObstacle : public Obstacle {
public:
    NonJumpableObstacle(int lane, float position) : Obstacle(lane, position) {}
    string getCollisionType(bool isJumping, bool isSliding) const override {
        return "full";  // Always causes collision, cannot jump over
    }
    virtual void draw(RenderWindow& window) = 0;
};

// Abstract class for obstacles that CAN be jumped over
class JumpableObstacle : public Obstacle {
public:
    JumpableObstacle(int lane, float position) : Obstacle(lane, position) {}
    string getCollisionType(bool isJumping, bool isSliding) const override {
        if (isJumping) {
            return "none";  // Can jump over
        }
        return "slight";  // Slight collision if not jumping
    }
    virtual void draw(RenderWindow& window) = 0;
};

// Non-Jumpable Obstacles
class Train : public NonJumpableObstacle {
public:
    Train(int lane, float position);
    void draw(RenderWindow& window) override;
    void setTexture(Texture& tex) override;
    string getCollisionType(bool isJumping, bool isSliding) const override;
};

// Jumpable Obstacles
class Barrier : public JumpableObstacle {
public:
    Barrier(int lane, float position);
    void draw(RenderWindow& window) override;
    string getCollisionType(bool isJumping, bool isSliding) const override;
};

class Cone : public JumpableObstacle {
public:
    Cone(int lane, float position);
    void draw(RenderWindow& window) override;
    void setTexture(Texture& tex) override;
    string getCollisionType(bool isJumping, bool isSliding) const override;
};

class Fence : public JumpableObstacle {
public:
    Fence(int lane, float position);
    void draw(RenderWindow& window) override;
    string getCollisionType(bool isJumping, bool isSliding) const override;
};

#endif
