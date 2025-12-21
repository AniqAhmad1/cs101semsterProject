#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>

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

void PlayMusic(std::string filename) {
    static sf::Music music;
    if (!music.openFromFile(filename)) {
        std::cout << "Warning: Could not load " << filename << std::endl;
        return;
    }
    music.setLooping(true);
    music.setVolume(100);
    music.play();
}



