#include <SFML/Graphics.hpp>

// Function to create a platform
sf::RectangleShape createPlatform(float x, float y, float width, float height, sf::Color color) {
    sf::RectangleShape platform;
    platform.setSize(sf::Vector2f(width, height));
    platform.setPosition(sf::Vector2f(x, y));
    platform.setFillColor(color);
    return platform;
}

// Function to create a wall
sf::RectangleShape createWall(float x, float y, float width, float height, sf::Color color) {
    sf::RectangleShape wall;
    wall.setSize(sf::Vector2f(width, height));
    wall.setPosition(sf::Vector2f(x, y));
    wall.setFillColor(color);
    return wall;
}

// Function to create an enemy sprite
sf::Sprite createEnemy(const sf::Texture& enemyTexture, float x, float y) {
    sf::Sprite enemy(enemyTexture);
    enemy.setPosition(sf::Vector2f(x, y));
    return enemy;
}