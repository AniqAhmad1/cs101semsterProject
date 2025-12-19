#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <cmath>
#include "utils.h"
#include "level_maker.h"
#include <SFML/Audio.hpp>
#include <iostream>

int main() {
    sf::RenderWindow window(sf::VideoMode(sf::Vector2u(800, 600)), "Practice");

    // -------- LOAD PLAYER TEXTURE --------
    sf::Texture playerTexture;
    if (!playerTexture.loadFromFile("player.png")) return -1;
    sf::Sprite player(playerTexture);
    player.setPosition(sf::Vector2f(100, 500));

    // -------- LOAD ENEMY TEXTURE --------
    sf::Texture enemyTexture;
    if (!enemyTexture.loadFromFile("enemy.png")) return -1;
    
    // -------- CREATE ENEMIES USING POINTERS --------
    const int enemyCount = 3;
    sf::Sprite* enemies[enemyCount];  // Array of POINTERS to Sprites
    
    // Allocate memory and create each enemy
    enemies[0] = new sf::Sprite(enemyTexture);
    enemies[0]->setPosition(sf::Vector2f(300, 500));
    
    enemies[1] = new sf::Sprite(enemyTexture);
    enemies[1]->setPosition(sf::Vector2f(500, 350));
    
    enemies[2] = new sf::Sprite(enemyTexture);
    enemies[2]->setPosition(sf::Vector2f(200, 200));
    
    // ... rest of game setup (music, platforms, walls) ...
    
    sf::Music music;
    if (!music.openFromFile("music.ogg")) {
        std::cout << "Warning: Could not load music.ogg" << std::endl;
    } else {
        music.setLooping(true);
        music.setVolume(100);
        music.play();
    }

    sf::Clock clock;
    float speed = 250;
    float jumpSpeed = 500;
    float gravity = 800;
    float yVelocity = 0;
    bool onPlatform = false;
        // -------- ENEMY SPEEDS -------- ADD THIS!
    float enemySpeed[enemyCount] = {100, -80, 120};

    const int platformCount = 10;
    sf::RectangleShape platforms[platformCount];
    platforms[0] = createPlatform(0, 550, 800, 50, sf::Color::Green);
    platforms[3] = createPlatform(375, 150, 100, 50, sf::Color::Blue);
    platforms[4] = createPlatform(325, 150, 100, 50, sf::Color::Blue);
    platforms[5] = createPlatform(425, 250, 200, 50, sf::Color::Blue);
    platforms[6] = createPlatform(175, 250, 200, 50, sf::Color::Blue);
    platforms[7] = createPlatform(100, 400, 275, 50, sf::Color::Blue);
    platforms[8] = createPlatform(425, 400, 275, 50, sf::Color::Blue);

    const int wallCount = 4;
    sf::RectangleShape walls[wallCount];
    walls[0] = createWall(0, 0, 30, 600, sf::Color::Red);
    walls[1] = createWall(770, 0, 30, 600, sf::Color::Red);
    walls[3] = createWall(0, 0, 800, 30, sf::Color::Red);
    walls[2] = createWall(375, 100, 50, 450, sf::Color::Yellow);

    while (window.isOpen()) {
        // -------- EVENTS --------
        while (true) {
            std::optional<sf::Event> opt = window.pollEvent();
            if (!opt.has_value()) break;
            sf::Event event = opt.value();
            if (event.is<sf::Event::Closed>())
                window.close();
        }

        float dt = clock.restart().asSeconds();
        sf::Vector2f moveDir(0, 0);
        sf::Vector2f prevPos = player.getPosition();

        // -------- HANDLE MOVEMENT --------
        handleHorizontalInput(moveDir);
        applyHorizontalMovement(player, moveDir, speed, dt);
        applyGravity(player, yVelocity, gravity, dt);

        // Move enemies smoothly
        moveEnemiesLeftRight(enemies, enemyCount, enemySpeed, dt);
        
        // -------- HANDLE COLLISIONS --------
        handleCollisions(player, playerTexture, window, platforms, platformCount, 
                        walls, wallCount, yVelocity, onPlatform, prevPos);
        
        // -------- HANDLE JUMP --------
        handleJump(yVelocity, onPlatform, jumpSpeed);

        // -------- DRAW --------
        window.clear(sf::Color::Black);
        
        for (int i = 0; i < platformCount; i++) {
            window.draw(platforms[i]);
        }
        
        for (int i = 0; i < wallCount; i++) {
            window.draw(walls[i]);
        }
        
        // Draw enemies - use * to dereference the pointer
        for (int i = 0; i < enemyCount; i++) {
            window.draw(*enemies[i]);  // * gets the actual Sprite from the pointer
        }
        
        window.draw(player);
        window.display();
    }
    
    // -------- CLEANUP - VERY IMPORTANT! --------
    // Delete the memory we allocated with 'new'
    for (int i = 0; i < enemyCount; i++) {
        delete enemies[i];
    }

    return 0;
}