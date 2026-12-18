#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <string>

using namespace sf;
using namespace std;

// Global textures
Texture brickTexture;
Texture groundTexture;
Texture borderTexture;

//global player animations//ziad's code
Texture idleAnimation;
Texture movementAnimation;
Texture jumpingAnimation;
Texture doubleJumpingAnimation;


struct Platform {
    RectangleShape shape;
    Platform(float x = 0, float y = 0, Texture* tex = nullptr) {
        shape.setSize(Vector2f(200, 50));
        if (tex != nullptr)
            shape.setTexture(tex);
        shape.setPosition(x, y);
    }
};

class SoundManager {
private:
    SoundBuffer jumpBuffer;
    SoundBuffer failingBuffer;
    Sound jumpSound;
    Sound failingSound;
    Music backgroundMusic;
    Music loginMusic;

public:
    SoundManager() {
        if (!jumpBuffer.loadFromFile("sounds/jump.ogg")) {
            cerr << "Error loading jump.ogg" << endl;
        }
        else {
            jumpSound.setBuffer(jumpBuffer);
        }

        if (!failingBuffer.loadFromFile("sounds/falling.ogg")) {
            cerr << "Error loading failing.ogg" << endl;
        }
        else {
            failingSound.setBuffer(failingBuffer);
        }

        if (!backgroundMusic.openFromFile("sounds/background.ogg")) {
            cerr << "Error loading background.ogg" << endl;
        }
        else {
            backgroundMusic.setLoop(true);
        }

        if (!loginMusic.openFromFile("sounds/login_music.ogg")) {
            cerr << "Error loading login_music.ogg" << endl;
        }
        else {
            loginMusic.setLoop(true);
        }
    }

    void playJumpSound() { jumpSound.play(); }
    void playFailingSound() { failingSound.play(); }
    void playBackgroundMusic() { backgroundMusic.play(); }
    void stopBackgroundMusic() { backgroundMusic.stop(); }
    void playLoginMusic() { loginMusic.play(); }
    void stopLoginMusic() { loginMusic.stop(); }
};

// Constants
const int sizee = 20;
const float gravity = 800.0f;
const float jumpVelocity = -500.0f;

const float groundY = 200000.0f;
const float tileRemoveTime = 5.0f;
const int width = 800;
const int height = 700;
const int numberOfPlatforms = 1000;

// Global variables
vector<Platform> platforms;
vector<Clock> tilesTimers(numberOfPlatforms); //farah's code  
vector<bool> platformTouched(numberOfPlatforms, false); //farah's code  

vector<Time> tileTimers(sizee);
RectangleShape borders[2];
RenderWindow window(VideoMode(800, 700), "Icy Tower Clone");
View view(Vector2f(0, 0), Vector2f(window.getSize().x, window.getSize().y));

Vector2f velocity(0.0f, 0.0f);
RectangleShape player(Vector2f(50, 50));
RectangleShape ground(Vector2f(1700, 500));
bool isJumping = false;
bool canDoubleJump = false;
bool isMoving = false;
int movementIndex = 0;
int idleIndex = 0;
int jumpIndex = 0;
int doublejumpIndex = 0;

bool gameStarted = false;

float deltaTime = 0.0f;
Font font;
Text scoreText;
int score = 0;


// Sound Manager
SoundManager soundManager;

// Game States
enum class State { Login, MainMenu, Playing, GameOver };


State currentState = State::Login;

// Login Menu Resources
string username;
Text loginText;
Text usernameText;
Text menuText;
RectangleShape cursor(Vector2f(2, 30));
Clock loginClock;
bool cursorVisible = true;
Texture loginBoxTexture;
Sprite loginBoxSprite;
Texture backgroundTexture;
Sprite backgroundSprite;
// Game Over Texts
Text gameOverText;
Text finalScoreText;
Text restartPromptText;


// Function declarations
void Start();
void Update();
void Draw();
void createTiles();
void createBorders();
void handlePlayerMovement();
void checkTileCollisions();
void collisionBorders();
void drawLoginMenu();
void updateTileDisappearance();   //farah's code



int main() {
    if (!font.loadFromFile("starbim.ttf")) {
        cerr << "Error loading font" << endl;
        return -1;
    }

    if (!backgroundTexture.loadFromFile("salma.png")) {
        cerr << "Error loading background image" << endl;
        return -1;
    }
    backgroundSprite.setTexture(backgroundTexture);

    loginBoxSprite.setTexture(loginBoxTexture);
    loginBoxSprite.setPosition(100, 100);
    loginBoxSprite.setScale(0.75f, 0.75f);

    loginText.setFont(font);
    loginText.setString("ENTER YOUR NAME");
    loginText.setCharacterSize(40);
    loginText.setPosition(200, 120);

    menuText.setFont(font);
    menuText.setString("PRESS ENTER TO START");
    menuText.setCharacterSize(40);
    menuText.setPosition(150, 50);

    usernameText.setFont(font);
    usernameText.setCharacterSize(30);
    usernameText.setPosition(220, 200);

    cursor.setFillColor(Color::White);
    cursor.setPosition(220 + usernameText.getGlobalBounds().width, 200);
    // Game Over UI
    gameOverText.setFont(font);
    gameOverText.setCharacterSize(60);
    gameOverText.setFillColor(Color::Red);
    gameOverText.setString("Game Over");
    gameOverText.setPosition(250, 200);

    finalScoreText.setFont(font);
    finalScoreText.setCharacterSize(40);
    finalScoreText.setFillColor(Color::White);

    restartPromptText.setFont(font);
    restartPromptText.setCharacterSize(30);
    restartPromptText.setFillColor(Color::White);
    restartPromptText.setString("Press Enter to Restart");
    restartPromptText.setPosition(200, 400);

    soundManager.playLoginMusic();
    Start();
    Clock clock;

    while (window.isOpen()) {
        deltaTime = clock.restart().asSeconds();
        Event event;

        while (window.pollEvent(event)) {
            if (event.type == Event::Closed)
                window.close();

            if (currentState == State::Login && event.type == Event::TextEntered) {
                if (event.text.unicode < 128) {
                    if (event.text.unicode == '\b') {
                        if (!username.empty()) {
                            username.pop_back();
                        }
                    }
                    else {
                        username += static_cast<char>(event.text.unicode);
                    }
                    usernameText.setString(username);
                }
            }

            if (event.type == Event::KeyPressed && event.key.code == Keyboard::Enter) {
                if (currentState == State::Login && !username.empty()) {
                    currentState = State::MainMenu;
                }
                else if (currentState == State::MainMenu) {
                    soundManager.stopLoginMusic();
                    soundManager.playBackgroundMusic();
                    Start();
                    gameStarted = true;
                    currentState = State::Playing;
                }
                else if (currentState == State::GameOver) {
                    score = 0;
                    scoreText.setString("Score: 0");
                    platformTouched.assign(numberOfPlatforms, false);
                    Start();
                    currentState = State::Playing;
                }

            }

            if (currentState == State::Playing && event.type == Event::KeyPressed && event.key.code == Keyboard::Space) {
                if (!isJumping) {
                    velocity.y = jumpVelocity;
                    isJumping = true;
                    canDoubleJump = true;
                    isMoving = true;
                    soundManager.playJumpSound();
                }
                else if (canDoubleJump) {
                    velocity.y = jumpVelocity;
                    canDoubleJump = false;
                    isMoving = true;
                    soundManager.playJumpSound();
                }
            }
        }

        if (currentState == State::Login && loginClock.getElapsedTime().asSeconds() > 0.5f) {
            cursorVisible = !cursorVisible;
            loginClock.restart();
        }

        if (currentState == State::Playing) {
            Update();
        }

        Draw();
    }

    return 0;
}

void Start() {
    srand(static_cast<unsigned>(time(0)));


    player.setOrigin(player.getSize().x / 2, player.getSize().y / 2);
    player.setPosition(100, groundY - player.getSize().y);
    createBorders();
    if (!idleAnimation.loadFromFile("idle.png") ||
        !movementAnimation.loadFromFile("movement.png") ||
        !jumpingAnimation.loadFromFile("jumpTexture.png") ||
        !doubleJumpingAnimation.loadFromFile("doublejumpTexture.png")) {
        cerr << "Error loading player animations!" << endl;
        exit(1);
    }


    if (!brickTexture.loadFromFile("loji.png") ||
        !groundTexture.loadFromFile("loji.png") ||
        !borderTexture.loadFromFile("loji.png")) {
        cerr << "Error loading textures!" << endl;
        exit(1);
    }

    borderTexture.setRepeated(true);
    groundTexture.setRepeated(true);

    createBorders();
    createTiles();

    ground.setTexture(&groundTexture);
    ground.setTextureRect(IntRect(0, 0, static_cast<int>(ground.getSize().x), static_cast<int>(ground.getSize().y)));
    ground.setPosition(-600, groundY -25);

    scoreText.setFont(font);
    scoreText.setCharacterSize(30);
    scoreText.setFillColor(Color::White);
    scoreText.setPosition(10, 10);
    scoreText.setString("Score: 0");
}

void Update() {
    handlePlayerMovement();
    checkTileCollisions();
    collisionBorders();
    updateTileDisappearance();
    view.setCenter(player.getPosition());
    window.setView(view);
}

void Draw() {
    window.clear(Color(31, 32, 34));
    window.draw(player);


    if (currentState == State::Login) {
        window.draw(backgroundSprite);
        window.draw(loginBoxSprite);
        window.draw(loginText);
        window.draw(usernameText);
        if (cursorVisible) {
            cursor.setPosition(220 + usernameText.getGlobalBounds().width, 200);
            window.draw(cursor);
        }
    }
    else if (currentState == State::MainMenu) {
        window.draw(backgroundSprite);
        window.draw(menuText);
    }
    else if (currentState == State::Playing) {
        window.draw(player);
        for (const auto& border : borders) window.draw(border);
        for (auto& platform : platforms) window.draw(platform.shape);
        window.draw(ground);
        window.setView(window.getDefaultView());
        window.draw(scoreText);
        window.setView(view);
    }
    else if (currentState == State::GameOver) {
        window.setView(window.getDefaultView());
        window.draw(backgroundSprite);
        window.draw(gameOverText);
        window.draw(finalScoreText);
        window.draw(restartPromptText);
    }



    window.display();
}

void handlePlayerMovement() {
    float moveSpeed = 300.0f;
    isMoving = false;


    if (Keyboard::isKeyPressed(Keyboard::Left)) {
        player.move(-moveSpeed * deltaTime, 0);
        player.setScale(-1, 1);
        isMoving = true;
    }
    if (Keyboard::isKeyPressed(Keyboard::Right)) {
        player.move(moveSpeed * deltaTime, 0);
        player.setScale(1, 1);
        isMoving = true;
    }

    //zeyad's code

    if (isMoving) {
        player.setTexture(&movementAnimation);
        player.setTextureRect(IntRect(movementIndex * 47, 0, 50, 47));
        movementIndex = (movementIndex + 1) % 3;
    }
    else {
        player.setTexture(&idleAnimation);
        player.setTextureRect(IntRect(idleIndex * 47, 0, 50, 47));
        idleIndex = (idleIndex + 1) % 3;
    }
    if (isJumping && !canDoubleJump) {
        isMoving = false;
        player.setTexture(&jumpingAnimation);
        player.setTextureRect(IntRect(jumpIndex * 50, 0, 50, 50));
        jumpIndex = (jumpIndex + 1) % 1;

    }
    if (canDoubleJump)
    {
        isMoving = false;
        player.setTexture(&doubleJumpingAnimation);
        player.setTextureRect(IntRect(doublejumpIndex * 50, 0, 50, 50));
        doublejumpIndex = (doublejumpIndex + 1) % 1;

    }


    velocity.y += gravity * deltaTime;
    player.move(0, velocity.y * deltaTime);

    if (player.getPosition().y + player.getSize().y >= groundY) {
        if (isJumping) {
            soundManager.playFailingSound();
            currentState = State::GameOver;
            finalScoreText.setString("Final Score: " + to_string(score));
            finalScoreText.setPosition(250, 300);
        }

        velocity.y = 0;
        isJumping = false;
        canDoubleJump = false;
    }
}

void checkTileCollisions() {
    for (size_t i = 0; i < platforms.size(); ++i) {
        if (player.getGlobalBounds().intersects(platforms[i].shape.getGlobalBounds())) {
            FloatRect intersection;
            if (player.getGlobalBounds().intersects(platforms[i].shape.getGlobalBounds(), intersection)) {
                if (intersection.width < intersection.height) {
                    if (player.getPosition().x < platforms[i].shape.getPosition().x)
                        player.move(-intersection.width, 0);
                    else
                        player.move(intersection.width, 0);
                }
                else {
                    if (player.getPosition().y < platforms[i].shape.getPosition().y) {
                        player.setPosition(player.getPosition().x, platforms[i].shape.getPosition().y - player.getSize().y +25);
                        velocity.y = 0;
                        isJumping = false;
                        canDoubleJump = false;
                        if (!platformTouched[i]) {
                            platformTouched[i] = true;
                            tilesTimers[i].restart();  //farah'code

                            score += 10;
                            scoreText.setString("Score: " + to_string(score));
                        }
                    }
                }
            }
        }
    }
}

//farah's code

void updateTileDisappearance() {
    for (size_t i = 0; i < platforms.size(); ) {
        if (platformTouched[i] && tilesTimers[i].getElapsedTime() >= sf::seconds(tileRemoveTime)) {
            // Remove tile after 5 seconds
            platforms.erase(platforms.begin() + i);
            tilesTimers.erase(tilesTimers.begin() + i);
            platformTouched.erase(platformTouched.begin() + i);
        }
        else {
            ++i;
        }
    }
}


void collisionBorders() {
    for (int i = 0; i < 2; i++) {
        if (player.getGlobalBounds().intersects(borders[i].getGlobalBounds())) {
            FloatRect PlayerBounds = player.getGlobalBounds();
            FloatRect BorderBounds = borders[i].getGlobalBounds();
            FloatRect intersection;

            if (PlayerBounds.intersects(BorderBounds, intersection)) {
                if (intersection.width < intersection.height) {
                    if (PlayerBounds.left < BorderBounds.left)
                        player.move(-intersection.width, 0);    //right collision  
                    else
                        player.move(intersection.width, 0);    //left collision
                }
                else {
                    if (PlayerBounds.top < BorderBounds.top)
						player.move(0, -intersection.height);   //down collision
                    else
						player.move(0, intersection.height);    //up collision
                }
            }
        }
    }
}

void createTiles() {
    platforms.clear();
    for (int i = 0; i < numberOfPlatforms; ++i) {
        float x = rand() % (width - 400);
        float y = i * 200.0f;
        platforms.emplace_back(x, y, &brickTexture);
    }
}

void createBorders() {
    for (auto& border : borders) {
        border.setSize(Vector2f(500, 200000));
        border.setTexture(&borderTexture);
        border.setTextureRect(IntRect(0, 0, border.getSize().x, border.getSize().y));
    }
    borders[0].setPosition(-600, 0);
    borders[1].setPosition(700, 0);
}