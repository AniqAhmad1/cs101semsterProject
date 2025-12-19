#include <SFML/Graphics.hpp>
#include <cmath>
#include <cstdlib>  // For rand()
#include <ctime>    // For time()

// Function to move enemies left and right
void moveEnemiesLeftRight(sf::Sprite* enemies[], int enemyCount, 
                          float enemySpeed[], float dt) {
    for (int i = 0; i < enemyCount; i++) {
        // Move the enemy horizontally
        enemies[i]->move(sf::Vector2f(enemySpeed[i] * dt, 0));
        
        // Get current position
        sf::Vector2f pos = enemies[i]->getPosition();
        
        // If enemy hits left edge, reverse direction (move right)
        if (pos.x < 0) {
            enemySpeed[i] = std::abs(enemySpeed[i]);  // Make positive
        }
        
        // If enemy hits right edge, reverse direction (move left)
        if (pos.x > 800 - 32) {  // 800 is window width, 32 is enemy width
            enemySpeed[i] = -std::abs(enemySpeed[i]);  // Make negative
        }
    }
}

// Function to check collision between player and platform
bool checkPlatformCollision(sf::Vector2f playerPos, sf::Vector2u playerSize, 
                           sf::Vector2f platformPos, sf::Vector2f platformSize,
                           float yVelocity, sf::Vector2f prevPlayerPos) {
    // Check if player overlaps platform horizontally and vertically
    bool horizontalOverlap = playerPos.x + playerSize.x > platformPos.x &&
                             playerPos.x < platformPos.x + platformSize.x;
    
    bool verticalOverlap = playerPos.y + playerSize.y >= platformPos.y &&
                           playerPos.y < platformPos.y + platformSize.y;

    // Check if player was above the platform in the previous frame
    bool wasAbove = prevPlayerPos.y + playerSize.y <= platformPos.y;

    // Return true if overlapping, falling, and coming from above
    return horizontalOverlap && verticalOverlap && yVelocity >= 0 && wasAbove;
}

// Function to check and resolve wall collision
void resolveWallCollision(sf::Vector2f& playerPos, sf::Vector2u playerSize,
                         sf::Vector2f wallPos, sf::Vector2f wallSize,
                         sf::Vector2f prevPlayerPos) {
    // Check if player overlaps with wall
    bool horizontalOverlap = playerPos.x + playerSize.x > wallPos.x &&
                             playerPos.x < wallPos.x + wallSize.x;
    
    bool verticalOverlap = playerPos.y + playerSize.y > wallPos.y &&
                           playerPos.y < wallPos.y + wallSize.y;

    if (horizontalOverlap && verticalOverlap) {
        // Calculate overlap amounts from each side
        float overlapLeft = (playerPos.x + playerSize.x) - wallPos.x;
        float overlapRight = (wallPos.x + wallSize.x) - playerPos.x;
        float overlapTop = (playerPos.y + playerSize.y) - wallPos.y;
        float overlapBottom = (wallPos.y + wallSize.y) - playerPos.y;

        // Find minimum overlap to determine collision side
        float minOverlap = std::min(std::min(overlapLeft, overlapRight), 
                                    std::min(overlapTop, overlapBottom));

        // Push player out from the side with minimum overlap
        if (minOverlap == overlapLeft) {
            playerPos.x = wallPos.x - playerSize.x;  // Push left
        } else if (minOverlap == overlapRight) {
            playerPos.x = wallPos.x + wallSize.x;    // Push right
        } else if (minOverlap == overlapTop) {
            playerPos.y = wallPos.y - playerSize.y;  // Push up
        } else if (minOverlap == overlapBottom) {
            playerPos.y = wallPos.y + wallSize.y;    // Push down
        }
    }
}

// -------- MOVEMENT FUNCTIONS --------

void handleHorizontalInput(sf::Vector2f& moveDir) {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
        moveDir.x -= 1;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
        moveDir.x += 1;
}

void applyHorizontalMovement(sf::Sprite& player, const sf::Vector2f& moveDir, float speed, float dt) {
    sf::Vector2f normalizedDir = moveDir;
    
    // Normalize diagonal movement (optional, not needed for horizontal-only)
    if (normalizedDir.x != 0) {
        float length = std::sqrt(normalizedDir.x * normalizedDir.x);
        normalizedDir /= length;
    }
    
    player.move(sf::Vector2f(normalizedDir.x * speed * dt, 0));
}

void applyGravity(sf::Sprite& player, float& yVelocity, float gravity, float dt) {
    yVelocity += gravity * dt;
    player.move(sf::Vector2f(0, yVelocity * dt));
}

void handleCollisions(sf::Sprite& player, const sf::Texture& playerTexture, 
                     const sf::RenderWindow& window, sf::RectangleShape platforms[], 
                     int platformCount, sf::RectangleShape walls[], int wallCount,
                     float& yVelocity, bool& onPlatform, const sf::Vector2f& prevPos) {
    sf::Vector2f pos = player.getPosition();
    sf::Vector2u texSize = playerTexture.getSize();
    sf::Vector2u winSize = window.getSize();

    // Reset platform flag
    onPlatform = false;

    // Screen boundaries
    if (pos.x < 0) pos.x = 0;
    if (pos.x + texSize.x > winSize.x) pos.x = winSize.x - texSize.x;
    if (pos.y + texSize.y > winSize.y) {
        pos.y = winSize.y - texSize.y;
        yVelocity = 0;
        onPlatform = true;
    }

    // Platform collision
    for (int i = 0; i < platformCount; i++) {
        sf::Vector2f platPos = platforms[i].getPosition();
        sf::Vector2f platSize = platforms[i].getSize();

        if (checkPlatformCollision(pos, texSize, platPos, platSize, yVelocity, prevPos)) {
            pos.y = platPos.y - texSize.y;
            yVelocity = 0;
            onPlatform = true;
        }
    }

    // Wall collision
    for (int i = 0; i < wallCount; i++) {
        sf::Vector2f wallPos = walls[i].getPosition();
        sf::Vector2f wallSize = walls[i].getSize();

        resolveWallCollision(pos, texSize, wallPos, wallSize, prevPos);
    }

    player.setPosition(pos);
}

void handleJump(float& yVelocity, bool& onPlatform, float jumpSpeed) {
    if (onPlatform && (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up) ||
                       sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))) {
        yVelocity = -jumpSpeed;
        onPlatform = false;
    }
}
