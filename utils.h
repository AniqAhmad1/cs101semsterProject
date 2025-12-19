#ifndef UTILS_H
#define UTILS_H
#include "utils.cpp"

// Function to check collision between player and platform
bool checkPlatformCollision(sf::Vector2f playerPos, sf::Vector2u playerSize,sf::Vector2f platformPos, sf::Vector2f platformSize,float yVelocity, sf::Vector2f prevPlayerPos);

// Function to check and resolve wall collision
void resolveWallCollision(sf::Vector2f& playerPos, sf::Vector2u playerSize,sf::Vector2f wallPos, sf::Vector2f wallSize,sf::Vector2f prevPlayerPos);

void handleHorizontalInput(sf::Vector2f& moveDir);

void applyHorizontalMovement(sf::Sprite& player, const sf::Vector2f& moveDir, float speed, float dt);

void applyGravity(sf::Sprite& player, float& yVelocity, float gravity, float dt);

void handleCollisions(sf::Sprite& player, const sf::Texture& playerTexture, 
                     const sf::RenderWindow& window, sf::RectangleShape platforms[], 
                     int platformCount, sf::RectangleShape walls[], int wallCount,
                     float& yVelocity, bool& onPlatform, const sf::Vector2f& prevPos);

void handleJump(float& yVelocity, bool& onPlatform, float jumpSpeed);

void moveEnemiesLeftRight(sf::Sprite* enemies[], int enemyCount, 
                          float enemySpeed[], float dt);

#endif // UTILS_H