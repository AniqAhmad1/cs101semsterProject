#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>

int main() {
    sf::RenderWindow window(sf::VideoMode(sf::Vector2u(800, 600)), "Sprite Sheet Example");

    // -------- LOAD SPRITE SHEET TEXTURE --------
    sf::Texture spriteSheet;
    if (!spriteSheet.loadFromFile("spritesheet.png")) {
        std::cout << "Error: Could not load spritesheet.png" << std::endl;
        return -1;
    }

    sf::Sprite player(spriteSheet);
    player.setPosition(sf::Vector2f(100, 500));

    // -------- SPRITE SHEET SETTINGS --------
    int frameWidth = 30;      // Width of each frame in pixels
    int frameHeight = 49;     // Height of each frame in pixels
    
    // Animation frame ranges (which frames to use)
    int idleStartFrame = 0;
    int idleFrameCount = 1;
    
    int walkStartFrame = 1;
    int walkFrameCount = 9;
    int walkRowY = 33;        // Walk animation is on row 1 (32 pixels down)
    
    int jumpStartFrame = 10;
    int jumpFrameCount = 8;
    int jumpRowY = 33;        // Jump animation is on row 2 (64 pixels down)

    // Current animation state
    int currentFrame = 0;
    float animationTimer = 1;
    float frameTime = 0.08f;   // Time per frame in seconds
    
    enum AnimState { IDLE, WALK, JUMP };
    AnimState currentState = IDLE;

    sf::Clock clock;
    float speed = 250;
    float jumpSpeed = 500;
    float gravity = 800;
    float yVelocity = 0;
    bool onPlatform = false;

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
        bool isMoving = false;

        // -------- HORIZONTAL MOVEMENT INPUT --------
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
            moveDir.x -= 1;
            isMoving = true;
            player.setScale(sf::Vector2f(1.f, 1.f));     // Flip sprite left
            player.setOrigin(sf::Vector2f(frameWidth, 0)); // Adjust origin for flipping
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
            moveDir.x += 1;
            isMoving = true;
            player.setScale(sf::Vector2f(-1.f, 1.f));      // Face right
            player.setOrigin(sf::Vector2f(0, 0));
        }

        // Movement
        player.move(sf::Vector2f(moveDir.x * speed * dt, 0));

        // Gravity
        yVelocity += gravity * dt;
        player.move(sf::Vector2f(0, yVelocity * dt));

        // Simple ground collision
        sf::Vector2f pos = player.getPosition();
        if (pos.y + frameHeight > 550) {
            pos.y = 550 - frameHeight;
            yVelocity = 0;
            onPlatform = true;
        }
        player.setPosition(pos);

        // -------- JUMP INPUT --------
        if (onPlatform && (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up) ||
                           sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))) {
            yVelocity = -jumpSpeed;
            onPlatform = false;
        }

        // -------- DETERMINE ANIMATION STATE --------
        AnimState newState;
        if (!onPlatform) {
            newState = JUMP;
        } else if (isMoving) {
            newState = WALK;
        } else {
            newState = IDLE;
        }

        // Reset animation if state changed
        if (newState != currentState) {
            currentState = newState;
            currentFrame = 0;
            animationTimer = 0;
        }

        // -------- UPDATE ANIMATION FRAME --------
        animationTimer += dt;
        if (animationTimer >= frameTime) {
            animationTimer = 0;
            
            // Advance frame based on current state
            if (currentState == IDLE) {
                currentFrame = (currentFrame + 1) % idleFrameCount;
            } else if (currentState == WALK) {
                currentFrame = (currentFrame + 1) % walkFrameCount;
            } else if (currentState == JUMP) {
                currentFrame = (currentFrame + 1) % jumpFrameCount;
            }
        }

        // -------- SET TEXTURE RECT (which part of sprite sheet to show) --------
        int frameX = 0;
        int frameY = 0;

        if (currentState == IDLE) {
            frameX = (idleStartFrame + currentFrame) * frameWidth;
            frameY = 0;
        } else if (currentState == WALK) {
            frameX = (walkStartFrame + currentFrame) * frameWidth;
            frameY = walkRowY;
        } else if (currentState == JUMP) {
            frameX = (jumpStartFrame + currentFrame) * frameWidth;
            frameY = jumpRowY;
        }

        player.setTextureRect(sf::IntRect(sf::Vector2i(frameX, frameY), sf::Vector2i(frameWidth, frameHeight)));

        // -------- DRAW --------
        window.clear(sf::Color::Black);
        
        // Draw ground
        sf::RectangleShape ground(sf::Vector2f(800, 50));
        ground.setPosition(sf::Vector2f(0, 550));
        ground.setFillColor(sf::Color::Green);
        window.draw(ground);
        
        window.draw(player);
        window.display();
    }

    return 0;
}