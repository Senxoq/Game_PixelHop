#include <SFML/Graphics.hpp>
#include "Player.h"
#include "Enemy.h"
#include "Platform.h"
#include "Coin.h"
#include <iostream>
#include <cmath>
#include <vector>



int main() {
    setlocale(LC_ALL, "Russian");
    const float WINDOW_WIDTH = 1000.f;
    const float WINDOW_HEIGHT = 800.f;
    const float GROUND_HEIGHT = 50.f;

    sf::RenderWindow window(sf::VideoMode((unsigned int)WINDOW_WIDTH, (unsigned int)WINDOW_HEIGHT), "Platformer Hero");
    sf::View view(sf::FloatRect(0.f, 0.f, WINDOW_WIDTH, WINDOW_HEIGHT));

    sf::Texture heroTexture;
    if (!heroTexture.loadFromFile("hero10.png")) {
        std::cout << "Не удалось загрузить hero.png" << std::endl;
        return -1;
    }
    Player player(heroTexture);

   
    sf::Texture skyTexture; skyTexture.loadFromFile("skyl.png");
    skyTexture.setRepeated(true);
    sf::Sprite sky(skyTexture);
    sky.setScale(1.f, WINDOW_HEIGHT / skyTexture.getSize().y);

    sf::Texture groundTexture; groundTexture.loadFromFile("ground.png");
    groundTexture.setRepeated(true);
    sf::Sprite ground(groundTexture);
    ground.setScale(1.f, GROUND_HEIGHT / groundTexture.getSize().y);
    sf::Texture enemyTexture; enemyTexture.loadFromFile("enemy_3.png");
    sf::Texture enemyTexture2; enemyTexture2.loadFromFile("enemy_2.png");
    sf::Texture enemyTexture3; enemyTexture3.loadFromFile("enemy.png");
    sf::Texture enemyTexture4; enemyTexture4.loadFromFile("enemy_4.png");
    sf::Texture enemyTexture5; enemyTexture5.loadFromFile("enemy_1.png");
    sf::Texture platformTexture; platformTexture.loadFromFile("platform.png");
    sf::Texture coinTexture; coinTexture.loadFromFile("coins.png");
    sf::Texture heartTexture; heartTexture.loadFromFile("hearth.png");

   
    std::vector<sf::Sprite> hearts;
    for (int i = 0; i < 3; i++) {
        sf::Sprite heart(heartTexture);
        heart.setScale(0.5f, 0.5f);
        hearts.push_back(heart);
    }

    
    std::vector<Enemy> enemies;
    enemies.emplace_back(enemyTexture, sf::Vector2f(400.f, 770.f), 200.f, 120.f, "moving");
    enemies.back().setDirection(false);
    enemies.emplace_back(enemyTexture5, sf::Vector2f(700.f, 770.f), 150.f, 170.f, "moving");
    enemies.emplace_back(enemyTexture3, sf::Vector2f(-700.f, 770.f), 100.f,50.f,"moving");
    enemies.emplace_back(enemyTexture4, sf::Vector2f(900.f, 370.f),0.f,0.f,"standing");
    enemies.emplace_back(enemyTexture4, sf::Vector2f(-300.f, 470.f),200.f,100.f,"moving");
    enemies.emplace_back(enemyTexture3, sf::Vector2f(1100.f, 770.f),0.f,0.f,"standing");
    enemies.back().setDirection(false);
    enemies.emplace_back(enemyTexture5, sf::Vector2f(1600.f, 770.f), 300.f, 100.f, "moving");
    enemies.emplace_back(enemyTexture4, sf::Vector2f(2500.f, 770.f), 0.f, 0.f, "standing");
    enemies.back().setDirection(false);
    enemies.emplace_back(enemyTexture2, sf::Vector2f(2800.f, 500.f), 0.f, 0.f, "standing");
    enemies.emplace_back(enemyTexture, sf::Vector2f(3000.f, 770.f), 400.f, 200.f, "moving");
    enemies.emplace_back(enemyTexture4, sf::Vector2f(4000.f, 570.f), 500.f, 300.f, "moving");
    enemies.emplace_back(enemyTexture3, sf::Vector2f(4200.f, 770.f), 0.f, 0.f, "standing");
    enemies.back().setDirection(false);
    enemies.emplace_back(enemyTexture2, sf::Vector2f(4600.f, 785.f), 300.f, 150.f, "moving");
    enemies.emplace_back(enemyTexture5, sf::Vector2f(4120.f, 370.f), 0.f, 0.f, "standing");
    enemies.back().setDirection(false);

    

    std::vector<Platform> platforms;
    platforms.emplace_back(platformTexture, sf::Vector2f(100.f, 550.f));
    platforms.emplace_back(platformTexture, sf::Vector2f(400.f, 450.f));
    platforms.emplace_back(platformTexture, sf::Vector2f(700.f, 350.f));
    platforms.emplace_back(platformTexture, sf::Vector2f(1200.f, 500.f));
    platforms.emplace_back(platformTexture, sf::Vector2f(1500.f,600.f));
    platforms.emplace_back(platformTexture, sf::Vector2f(2400.f, 300.f));
    platforms.emplace_back(platformTexture, sf::Vector2f(2000.f, 500.f));
    platforms.emplace_back(platformTexture, sf::Vector2f(2700.f, 450.f));
    platforms.emplace_back(platformTexture, sf::Vector2f(3500.f, 550.f));
    platforms.emplace_back(platformTexture, sf::Vector2f(3900.f, 350.f));
    platforms.emplace_back(platformTexture, sf::Vector2f(4500.f, 450.f));
    for (auto& p : platforms) p.setScale(2.f, 1.5f);

    std::vector<Coin> coins;
    coins.emplace_back(coinTexture, sf::Vector2f(200.f, 650.f));
    coins.emplace_back(coinTexture, sf::Vector2f(500.f, 600.f));
    coins.emplace_back(coinTexture, sf::Vector2f(200.f, 400.f));
    coins.emplace_back(coinTexture, sf::Vector2f(-700.f, 600.f));
    coins.emplace_back(coinTexture, sf::Vector2f(-740.f, 600.f));
    coins.emplace_back(coinTexture, sf::Vector2f(-790.f, 600.f));
    coins.emplace_back(coinTexture, sf::Vector2f(1290.f, 600.f));
    coins.emplace_back(coinTexture, sf::Vector2f(1100.f, 400.f)); 
    coins.emplace_back(coinTexture, sf::Vector2f(2500.f, 200.f));
    coins.emplace_back(coinTexture, sf::Vector2f(2100.f, 400.f));
    coins.emplace_back(coinTexture, sf::Vector2f(2050.f, 400.f));
    coins.emplace_back(coinTexture, sf::Vector2f(2750.f, 600.f));
    coins.emplace_back(coinTexture, sf::Vector2f(3550.f, 600.f));
    coins.emplace_back(coinTexture, sf::Vector2f(3850.f, 650.f));
    coins.emplace_back(coinTexture, sf::Vector2f(4650.f, 550.f));
    coins.emplace_back(coinTexture, sf::Vector2f(4850.f, 650.f));
    coins.emplace_back(coinTexture, sf::Vector2f(4950.f, 550.f));
    coins.emplace_back(coinTexture, sf::Vector2f(4550.f, 350.f));
    coins.emplace_back(coinTexture, sf::Vector2f(3950.f, 250.f));
     coins.emplace_back(coinTexture, sf::Vector2f(4000.f, 250.f));
     coins.emplace_back(coinTexture, sf::Vector2f(2790.f, 350.f));
    int score = 0;

    sf::Clock clock;
    sf::Clock damageClock;
    float invincibleTime = 1.f;

    
    sf::Font font; font.loadFromFile("arialmt.ttf");
    sf::Text gameOverText;
    gameOverText.setFont(font);
    gameOverText.setString("Game Over\nPress Enter to play again");
    gameOverText.setCharacterSize(48);
    gameOverText.setFillColor(sf::Color::White);

    sf::Text scoreText;
    scoreText.setFont(font);
    scoreText.setCharacterSize(32);
    scoreText.setFillColor(sf::Color::Yellow);

    bool isGameOver = false;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) window.close();
            if (isGameOver && event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter) {
                player.reset();
                for (auto& heart : hearts) heart.setColor(sf::Color::White);
                score = 0;
                isGameOver = false;
            }
        }

        float deltaTime = clock.restart().asSeconds();

        if (!isGameOver) {
            player.handleInput(deltaTime);
            player.update(deltaTime);

            
            sf::FloatRect pB = player.getCollisionBounds();

            float leftBoundary = -800.f;
            if (player.getPosition().x < leftBoundary - 1.f) {
                player.setPosition(leftBoundary, player.getPosition().y);
                if (player.getVelocityX() < 0) player.setVelocityX(0.f);
            }

            float rightBoundary = 5000.f;
            if (pB.left + pB.width > rightBoundary - 1.f) {
                player.setPosition(rightBoundary - pB.width + 20.f, player.getPosition().y);
                if (player.getVelocityX() > 0) player.setVelocityX(0.f);
            }

            float topBoundary = 0.f;
            if (pB.top < topBoundary) {
                if (player.getVelocityY() < 0) {
                    player.setVelocityY(0.f);
                }
            }

            for (auto& e : enemies) e.update(deltaTime);
            for (auto& coin : coins) coin.update(deltaTime);

           
            for (auto& e : enemies) {
                if (player.getCollisionBounds().intersects(e.getCollisionBounds())) {
                    if (damageClock.getElapsedTime().asSeconds() > invincibleTime) {
                        player.takeDamage();
                        damageClock.restart();
                        int lostIndex = player.getLives();
                        if (lostIndex >= 0 && lostIndex < (int)hearts.size()) {
                            hearts[lostIndex].setColor(sf::Color(255, 255, 255, 50));
                        }
                        if (player.isDead()) isGameOver = true;
                    }
                }
            }

            
            bool standingOnPlatform = false;
            const float EPS = 2.f;

            sf::FloatRect playerBounds = player.getCollisionBounds();
            float vx = player.getVelocityX();
            float vy = player.getVelocityY();

            float nextLeft = playerBounds.left + vx * deltaTime;
            float nextRight = playerBounds.left + playerBounds.width + vx * deltaTime;
            float nextTop = playerBounds.top + vy * deltaTime;
            float nextBottom = playerBounds.top + playerBounds.height + vy * deltaTime;

            
            for (auto& plat : platforms) {
                sf::FloatRect platB = plat.getCollisionBounds();
                bool xOverlap = (nextRight > platB.left + EPS) && (nextLeft < platB.left + platB.width - EPS);

                
                if (vy > 0 && xOverlap &&
                    playerBounds.top + playerBounds.height <= platB.top + EPS &&
                    nextBottom >= platB.top) {
                    player.setPosition(player.getPosition().x, platB.top+13.f);
                    player.setVelocityY(0.f);
                    player.stopFalling();
                    player.setOnGround(true);
                    standingOnPlatform = true;
                }
                    
                else if (vy < 0 && xOverlap &&
                    playerBounds.top >= platB.top + platB.height - EPS &&
                    nextTop <= platB.top + platB.height) {
                    player.setVelocityY(0.f);
                    player.setOnGround(false);
                }
                }

              
                playerBounds = player.getCollisionBounds();
                nextLeft = playerBounds.left + vx * deltaTime;
                nextRight = playerBounds.left + playerBounds.width + vx * deltaTime;
                nextTop = playerBounds.top + vy * deltaTime;
                nextBottom = playerBounds.top + playerBounds.height + vy * deltaTime;

                for (auto& plat : platforms) {
                    sf::FloatRect platB = plat.getCollisionBounds();
                    bool yOverlap = (nextBottom > platB.top + EPS) && (nextTop < platB.top + platB.height - EPS);

                   
                    if (vx > 0 && yOverlap &&
                        nextRight >= platB.left && playerBounds.left < platB.left) {
                        float newX = platB.left - playerBounds.width;
                        player.setPosition(newX+25.f, player.getPosition().y);
                        player.setVelocityX(0.f);
                    }
                   
                    else if (vx < 0 && yOverlap &&
                        nextLeft <= platB.left + platB.width && playerBounds.left > platB.left) {
                        float newX = platB.left + platB.width;
                        player.setPosition(newX + 25.f, player.getPosition().y);
                        player.setVelocityX(0.f);
                    }

                }

                
                if (!standingOnPlatform && player.getPosition().y < player.getGroundLevel()) {
                    player.setOnGround(false);
                }

              
                for (auto& coin : coins) {
                    if (!coin.isCollected() && player.getCollisionBounds().intersects(coin.getBounds())) {
                        coin.collect();
                        score++;
                    }
                }
            }

            window.clear();

            if (isGameOver) {
                sf::FloatRect textRect = gameOverText.getLocalBounds();
                gameOverText.setOrigin(textRect.width / 2.f, textRect.height / 2.f);
                gameOverText.setPosition(view.getCenter().x, view.getCenter().y);
                window.draw(gameOverText);
            }
            else {
                view.setCenter(player.getPosition().x, WINDOW_HEIGHT / 2.f);
                window.setView(view);

                sf::Vector2f viewCenter = view.getCenter();
                sf::Vector2f viewSize = view.getSize();
                sf::Vector2f topLeft(viewCenter.x - viewSize.x / 2.f,
                    viewCenter.y - viewSize.y / 2.f);

                for (int i = 0; i < (int)hearts.size(); i++) {
                    hearts[i].setPosition(topLeft.x + 20.f + i * (heartTexture.getSize().x * 0.5f + 10.f),
                        topLeft.y + 20.f);
                }

                scoreText.setPosition(topLeft.x + 20.f, topLeft.y + 80.f);
                scoreText.setString("Score: " + std::to_string(score));

                
                float skyWidth = skyTexture.getSize().x * sky.getScale().x;
                float skyBaseIndex = std::floor((view.getCenter().x * 0.5f) / skyWidth);
                for (int i = -10; i <= 10; i++) {
                    sky.setPosition((skyBaseIndex + i) * skyWidth,
                        view.getCenter().y - WINDOW_HEIGHT / 2.f);
                    window.draw(sky);
                }

               
                float groundWidth = groundTexture.getSize().x * ground.getScale().x;
                int groundBaseIndex = static_cast<int>(std::floor(player.getPosition().x / groundWidth));
                for (int i = -3; i <= 3; i++) {
                    ground.setPosition((groundBaseIndex + i) * groundWidth,
                        view.getCenter().y + WINDOW_HEIGHT / 2.f - GROUND_HEIGHT);
                    window.draw(ground);
                }

                
                player.draw(window);
                for (auto& p : platforms) p.draw(window);
                for (auto& e : enemies) e.draw(window);
                for (auto& coin : coins) coin.draw(window);
                for (auto& heart : hearts) window.draw(heart);
                window.draw(scoreText);

               
               
            }

            window.display();
        }

        return 0;
    }

                