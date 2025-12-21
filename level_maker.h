#ifndef LEVEL_MAKER_H
#define LEVEL_MAKER_H
#include "level_maker.cpp"

// Function to create a platform
sf::RectangleShape createPlatform(float x, float y, float width, float height, sf::Color color);
// Function to create a wall
sf::RectangleShape createWall(float x, float y, float width, float height, sf::Color color);
// Function to play background music
void PlayMusic(std::string filename);
#endif // LEVEL_MAKER_H