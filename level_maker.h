#ifndef LEVEL_MAKER_H
#define LEVEL_MAKER_H
#include "level_maker.cpp"

// Function to create a platform
sf::RectangleShape createPlatform(float x, float y, float width, float height, sf::Color color);
// Function to create a wall
sf::RectangleShape createWall(float x, float y, float width, float height, sf::Color color);
// Function to create an enemy sprite
sf::Sprite createEnemy(const sf::Texture& enemyTexture, float x, float y);

#endif // LEVEL_MAKER_H