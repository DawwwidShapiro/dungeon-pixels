#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_mixer.h>
#include <iostream>
#include <vector>
#include <memory>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <string>

// Game constants
const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 600;
const int TILE_SIZE = 32;

// Utility structures
struct Vector2 {
    float x, y;
    Vector2(float x = 0, float y = 0) : x(x), y(y) {}
    Vector2 operator+(const Vector2& other) const { return Vector2(x + other.x, y + other.y); }
    Vector2 operator-(const Vector2& other) const { return Vector2(x - other.x, y - other.y); }
    Vector2 operator*(float scalar) const { return Vector2(x * scalar, y * scalar); }
    float Length() const { return sqrt(x * x + y * y); }
};

enum class GameState { MENU, PLAYING, VICTORY, GAME_OVER };
enum class Direction { UP, DOWN, LEFT, RIGHT };
enum class EnemyType { BANDIT, SKELETON, BAT, WIZARD };

// Game classes
class Player {
public:
    Vector2 pos;
    int health, maxHealth, score;
    Direction dir;
    bool attacking;
    float attackTimer;
    
    Player(float x, float y) : pos(x, y), health(100), maxHealth(100), score(0), 
                              dir(Direction::DOWN), attacking(false), attackTimer(0) {}
    
    void Update(float dt) {
        if (attacking) {
            attackTimer -= dt;
            if (attackTimer <= 0) attacking = false;
        }
    }
    
    void Attack() {
        if (!attacking) {
            attacking = true;
            attackTimer = 0.3f;
        }
    }
    
    SDL_Rect GetBounds() const {
        return {(int)pos.x, (int)pos.y, TILE_SIZE, TILE_SIZE};
    }
};

class Enemy {
public:
    Vector2 pos;
    EnemyType type;
    int health;
    bool alive;
    float aiTimer;
    
    Enemy(EnemyType t, float x, float y) : pos(x, y), type(t), alive(true), aiTimer(0) {
        switch(t) {
            case EnemyType::BANDIT: health = 30; break;
            case EnemyType::SKELETON: health = 50; break;
            case EnemyType::BAT: health = 20; break;
            case EnemyType::WIZARD: health = 100; break;
        }
    }
    
    void Update(float dt, Player& player) {
        if (!alive) return;
        aiTimer += dt;
        
        // Simple AI - move towards player occasionally
        if (aiTimer > 1.0f) {
            Vector2 dir = player.pos - pos;
            if (dir.Length() > 0 && dir.Length() < 200) {
                pos.x += (dir.x > 0 ? 1 : -1) * 20 * dt;
                pos.y += (dir.y > 0 ? 1 : -1) * 20 * dt;
            }
            aiTimer = 0;
        }
    }
    
    SDL_Rect GetBounds() const {
        return {(int)pos.x, (int)pos.y, TILE_SIZE, TILE_SIZE};
    }
};

class GameMap {
public:
    int level;
    std::vector<SDL_Rect> walls;
    
    GameMap() : level(0) {
        GenerateLevel();
    }
    
    void GenerateLevel() {
        walls.clear();
        // Create some walls based on level
        for (int i = 0; i < 10 + level * 5; i++) {
            int x = (rand() % (SCREEN_WIDTH / TILE_SIZE)) * TILE_SIZE;
            int y = (rand() % (SCREEN_HEIGHT / TILE_SIZE)) * TILE_SIZE;
            walls.push_back({x, y, TILE_SIZE, TILE_SIZE});
        }
    }
    
    bool IsWalkable(const SDL_Rect& bounds) const {
        for (const auto& wall : walls) {
            if (SDL_HasIntersection(&bounds, &wall)) return false;
        }
        return bounds.x >= 0 && bounds.y >= 0 && 
               bounds.x + bounds.w <= SCREEN_WIDTH && 
               bounds.y + bounds.h <= SCREEN_HEIGHT;
    }
};

class Game {
public:
    SDL_Window* window;
    SDL_Renderer* renderer;
    TTF_Font* font;
    GameState state;
    Player player;
    std::vector<std::unique_ptr<Enemy>> enemies;
    GameMap gameMap;
    bool running;
    Uint32 lastTime;
    
    Game() : window(nullptr), renderer(nullptr), font(nullptr), 
             state(GameState::MENU), player(100, 100), running(true) {
        srand((unsigned int)time(nullptr));
    }
    
    bool Initialize() {
        if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) < 0) return false;
        if (!(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG)) return false;
        if (TTF_Init() == -1) return false;
        
        window = SDL_CreateWindow("Dungeon Pixels - Complete RPG",
            SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
            SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);
        if (!window) return false;
        
        renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
        if (!renderer) return false;
        
        // Try to load font, fallback to nullptr if not available
        font = TTF_OpenFont("assets/fonts/font.ttf", 18);
        
        SpawnEnemies();
        return true;
    }
    
    void SpawnEnemies() {
        enemies.clear();
        int enemyCount = 3 + gameMap.level;
        for (int i = 0; i < enemyCount; i++) {
            EnemyType type = (EnemyType)(rand() % 4);
            float x = (float)(rand() % (SCREEN_WIDTH - TILE_SIZE));
            float y = (float)(rand() % (SCREEN_HEIGHT - TILE_SIZE));
            enemies.push_back(std::make_unique<Enemy>(type, x, y));
        }
    }
    
    void Run() {
        lastTime = SDL_GetTicks();
        
        while (running) {
            Uint32 currentTime = SDL_GetTicks();
            float deltaTime = (currentTime - lastTime) / 1000.0f;
            lastTime = currentTime;
            
            HandleEvents();
            Update(deltaTime);
            Render();
            
            SDL_Delay(16); // ~60 FPS
        }
    }
    
    void HandleEvents() {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) {
                running = false;
            }
            
            if (e.type == SDL_KEYDOWN) {
                switch (e.key.keysym.sym) {
                    case SDLK_ESCAPE:
                        if (state == GameState::PLAYING) {
                            state = GameState::MENU;
                        } else {
                            running = false;
                        }
                        break;
                    case SDLK_RETURN:
                        if (state == GameState::MENU || state == GameState::GAME_OVER) {
                            StartNewGame();
                        }
                        break;
                    case SDLK_SPACE:
                        if (state == GameState::PLAYING) {
                            player.Attack();
                        }
                        break;
                }
            }
        }
        
        if (state == GameState::PLAYING) {
            const Uint8* keys = SDL_GetKeyboardState(NULL);
            
            Vector2 newPos = player.pos;
            if (keys[SDL_SCANCODE_W] || keys[SDL_SCANCODE_UP]) {
                newPos.y -= 150 * (1.0f/60.0f);
                player.dir = Direction::UP;
            }
            if (keys[SDL_SCANCODE_S] || keys[SDL_SCANCODE_DOWN]) {
                newPos.y += 150 * (1.0f/60.0f);
                player.dir = Direction::DOWN;
            }
            if (keys[SDL_SCANCODE_A] || keys[SDL_SCANCODE_LEFT]) {
                newPos.x -= 150 * (1.0f/60.0f);
                player.dir = Direction::LEFT;
            }
            if (keys[SDL_SCANCODE_D] || keys[SDL_SCANCODE_RIGHT]) {
                newPos.x += 150 * (1.0f/60.0f);
                player.dir = Direction::RIGHT;
            }
            
            SDL_Rect newBounds = {(int)newPos.x, (int)newPos.y, TILE_SIZE, TILE_SIZE};
            if (gameMap.IsWalkable(newBounds)) {
                player.pos = newPos;
            }
        }
    }
    
    void Update(float deltaTime) {
        if (state != GameState::PLAYING) return;
        
        player.Update(deltaTime);
        
        // Update enemies
        for (auto& enemy : enemies) {
            enemy->Update(deltaTime, player);
        }
        
        // Check combat
        if (player.attacking) {
            SDL_Rect attackRect = GetAttackRect();
            for (auto& enemy : enemies) {
                if (enemy->alive && SDL_HasIntersection(&attackRect, &enemy->GetBounds())) {
                    enemy->health -= 25;
                    if (enemy->health <= 0) {
                        enemy->alive = false;
                        player.score += GetEnemyScore(enemy->type);
                    }
                }
            }
        }
        
        // Check enemy attacks on player
        for (const auto& enemy : enemies) {
            if (enemy->alive && SDL_HasIntersection(&player.GetBounds(), &enemy->GetBounds())) {
                player.health -= 1; // Damage over time when touching enemies
                if (player.health <= 0) {
                    state = GameState::GAME_OVER;
                }
            }
        }
        
        // Check level completion
        bool allEnemiesDead = true;
        for (const auto& enemy : enemies) {
            if (enemy->alive) {
                allEnemiesDead = false;
                break;
            }
        }
        
        if (allEnemiesDead) {
            if (gameMap.level >= 2) {
                state = GameState::VICTORY;
            } else {
                NextLevel();
            }
        }
    }
    
    SDL_Rect GetAttackRect() const {
        SDL_Rect attackRect = player.GetBounds();
        switch (player.dir) {
            case Direction::UP:
                attackRect.y -= TILE_SIZE;
                break;
            case Direction::DOWN:
                attackRect.y += TILE_SIZE;
                break;
            case Direction::LEFT:
                attackRect.x -= TILE_SIZE;
                break;
            case Direction::RIGHT:
                attackRect.x += TILE_SIZE;
                break;
        }
        return attackRect;
    }
    
    int GetEnemyScore(EnemyType type) const {
        switch (type) {
            case EnemyType::BANDIT: return 50;
            case EnemyType::SKELETON: return 75;
            case EnemyType::BAT: return 25;
            case EnemyType::WIZARD: return 200;
            default: return 10;
        }
    }
    
    void NextLevel() {
        gameMap.level++;
        gameMap.GenerateLevel();
        SpawnEnemies();
        player.health = player.maxHealth; // Restore health
        player.pos = Vector2(100, 100); // Reset position
    }
    
    void StartNewGame() {
        state = GameState::PLAYING;
        gameMap.level = 0;
        gameMap.GenerateLevel();
        player = Player(100, 100);
        SpawnEnemies();
    }
    
    void Render() {
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        
        switch (state) {
            case GameState::MENU:
                RenderMenu();
                break;
            case GameState::PLAYING:
                RenderGame();
                break;
            case GameState::VICTORY:
                RenderVictory();
                break;
            case GameState::GAME_OVER:
                RenderGameOver();
                break;
        }
        
        SDL_RenderPresent(renderer);
    }
    
    void RenderMenu() {
        // Title
        RenderText("DUNGEON PIXELS", SCREEN_WIDTH/2 - 100, 150, {255, 255, 255, 255});
        RenderText("Complete Retro RPG", SCREEN_WIDTH/2 - 80, 200, {200, 200, 200, 255});
        
        // Instructions
        RenderText("Press ENTER to Start", SCREEN_WIDTH/2 - 80, 300, {255, 255, 0, 255});
        RenderText("Controls: WASD/Arrows to move", SCREEN_WIDTH/2 - 120, 350, {200, 200, 200, 255});
        RenderText("SPACE to attack, ESC for menu", SCREEN_WIDTH/2 - 120, 380, {200, 200, 200, 255});
        
        // Story
        RenderText("Quest: Defeat the evil wizard!", SCREEN_WIDTH/2 - 120, 450, {255, 200, 100, 255});
        RenderText("Journey through 3 levels to victory!", SCREEN_WIDTH/2 - 140, 480, {255, 200, 100, 255});
    }
    
    void RenderGame() {
        // Render walls
        SDL_SetRenderDrawColor(renderer, 100, 100, 100, 255);
        for (const auto& wall : gameMap.walls) {
            SDL_RenderFillRect(renderer, &wall);
        }
        
        // Render enemies
        for (const auto& enemy : enemies) {
            if (enemy->alive) {
                RenderEnemy(*enemy);
            }
        }
        
        // Render player
        RenderPlayer();
        
        // Render attack indicator
        if (player.attacking) {
            SDL_Rect attackRect = GetAttackRect();
            SDL_SetRenderDrawColor(renderer, 255, 255, 0, 128);
            SDL_RenderFillRect(renderer, &attackRect);
        }
        
        // Render UI
        RenderUI();
    }
    
    void RenderPlayer() {
        SDL_Rect playerRect = player.GetBounds();
        SDL_SetRenderDrawColor(renderer, 0, 100, 255, 255); // Blue knight
        SDL_RenderFillRect(renderer, &playerRect);
        
        // Direction indicator
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_Rect dirRect = {playerRect.x + 12, playerRect.y + 12, 8, 8};
        switch (player.dir) {
            case Direction::UP: dirRect.y = playerRect.y + 4; break;
            case Direction::DOWN: dirRect.y = playerRect.y + 20; break;
            case Direction::LEFT: dirRect.x = playerRect.x + 4; break;
            case Direction::RIGHT: dirRect.x = playerRect.x + 20; break;
        }
        SDL_RenderFillRect(renderer, &dirRect);
    }
    
    void RenderEnemy(const Enemy& enemy) {
        SDL_Rect enemyRect = enemy.GetBounds();
        
        switch (enemy.type) {
            case EnemyType::BANDIT:
                SDL_SetRenderDrawColor(renderer, 139, 69, 19, 255); // Brown
                break;
            case EnemyType::SKELETON:
                SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255); // White
                break;
            case EnemyType::BAT:
                SDL_SetRenderDrawColor(renderer, 64, 64, 64, 255); // Dark gray
                break;
            case EnemyType::WIZARD:
                SDL_SetRenderDrawColor(renderer, 128, 0, 128, 255); // Purple
                break;
        }
        
        SDL_RenderFillRect(renderer, &enemyRect);
        
        // Health indicator
        if (enemy.health < GetMaxEnemyHealth(enemy.type)) {
            SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
            SDL_Rect healthRect = {enemyRect.x, enemyRect.y - 8, 
                                 (enemyRect.w * enemy.health) / GetMaxEnemyHealth(enemy.type), 4};
            SDL_RenderFillRect(renderer, &healthRect);
        }
    }
    
    int GetMaxEnemyHealth(EnemyType type) const {
        switch (type) {
            case EnemyType::BANDIT: return 30;
            case EnemyType::SKELETON: return 50;
            case EnemyType::BAT: return 20;
            case EnemyType::WIZARD: return 100;
            default: return 10;
        }
    }
    
    void RenderUI() {
        // Health bar
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
        SDL_Rect healthBg = {10, 10, 200, 20};
        SDL_RenderFillRect(renderer, &healthBg);
        
        SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
        SDL_Rect healthBar = {10, 10, (200 * player.health) / player.maxHealth, 20};
        SDL_RenderFillRect(renderer, &healthBar);
        
        // Health text
        std::string healthText = "Health: " + std::to_string(player.health) + "/" + std::to_string(player.maxHealth);
        RenderText(healthText, 15, 35, {255, 255, 255, 255});
        
        // Score
        std::string scoreText = "Score: " + std::to_string(player.score);
        RenderText(scoreText, 15, 60, {255, 255, 0, 255});
        
        // Level
        std::string levelText = "Level: " + std::to_string(gameMap.level + 1) + "/3";
        RenderText(levelText, 15, 85, {100, 255, 100, 255});
        
        // Level names
        std::string levelName;
        switch (gameMap.level) {
            case 0: levelName = "Village"; break;
            case 1: levelName = "Dark Forest"; break;
            case 2: levelName = "Evil Dungeon"; break;
            default: levelName = "Unknown"; break;
        }
        RenderText(levelName, 15, 110, {200, 200, 255, 255});
    }
    
    void RenderVictory() {
        RenderText("VICTORY!", SCREEN_WIDTH/2 - 50, 200, {255, 215, 0, 255});
        RenderText("The evil wizard is defeated!", SCREEN_WIDTH/2 - 120, 250, {255, 255, 255, 255});
        RenderText("The kingdom is saved!", SCREEN_WIDTH/2 - 100, 280, {255, 255, 255, 255});
        
        std::string scoreText = "Final Score: " + std::to_string(player.score);
        RenderText(scoreText, SCREEN_WIDTH/2 - 80, 350, {255, 255, 0, 255});
        
        RenderText("Press ENTER for new game", SCREEN_WIDTH/2 - 100, 450, {200, 200, 200, 255});
        RenderText("Press ESC to quit", SCREEN_WIDTH/2 - 80, 480, {200, 200, 200, 255});
    }
    
    void RenderGameOver() {
        RenderText("GAME OVER", SCREEN_WIDTH/2 - 60, 200, {255, 0, 0, 255});
        RenderText("The knight has fallen...", SCREEN_WIDTH/2 - 100, 250, {255, 255, 255, 255});
        
        std::string scoreText = "Score: " + std::to_string(player.score);
        RenderText(scoreText, SCREEN_WIDTH/2 - 50, 320, {255, 255, 0, 255});
        
        RenderText("Press ENTER to try again", SCREEN_WIDTH/2 - 100, 400, {200, 200, 200, 255});
        RenderText("Press ESC to quit", SCREEN_WIDTH/2 - 80, 430, {200, 200, 200, 255});
    }
    
    void RenderText(const std::string& text, int x, int y, SDL_Color color) {
        if (!font) {
            // Fallback: render simple rectangles for text
            SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
            SDL_Rect textRect = {x, y, (int)text.length() * 8, 16};
            SDL_RenderDrawRect(renderer, &textRect);
            return;
        }
        
        SDL_Surface* textSurface = TTF_RenderText_Solid(font, text.c_str(), color);
        if (!textSurface) return;
        
        SDL_Texture* textTexture = SDL_CreateTextureFromSurface(renderer, textSurface);
        if (!textTexture) {
            SDL_FreeSurface(textSurface);
            return;
        }
        
        SDL_Rect destRect = {x, y, textSurface->w, textSurface->h};
        SDL_RenderCopy(renderer, textTexture, NULL, &destRect);
        
        SDL_DestroyTexture(textTexture);
        SDL_FreeSurface(textSurface);
    }
    
    void Shutdown() {
        if (font) TTF_CloseFont(font);
        if (renderer) SDL_DestroyRenderer(renderer);
        if (window) SDL_DestroyWindow(window);
        
        TTF_Quit();
        IMG_Quit();
        SDL_Quit();
    }
};

int main(int argc, char* argv[]) {
    Game game;
    
    if (!game.Initialize()) {
        std::cerr << "Failed to initialize game" << std::endl;
        return -1;
    }
    
    std::cout << "Starting Dungeon Pixels Complete RPG..." << std::endl;
    
    game.Run();
    game.Shutdown();
    
    return 0;
}