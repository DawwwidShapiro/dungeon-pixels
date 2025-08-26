#pragma once

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_mixer.h>
#include <memory>
#include <vector>

class Player;
class Enemy;
class GameMap;
class HUD;
class AssetManager;

enum class GameState {
    MENU,
    PLAYING,
    INVENTORY,
    GAME_OVER,
    VICTORY
};

class Game {
public:
    Game();
    ~Game();

    bool Initialize();
    void Run();
    void Shutdown();

private:
    void HandleEvents();
    void Update(float deltaTime);
    void Render();
    
    void RenderMenu();
    void RenderGame();
    void RenderInventory();
    void RenderGameOver();
    void RenderVictory();
    
    void UpdateGame(float deltaTime);
    void HandleGameInput(SDL_Event& event);
    void HandleMenuInput(SDL_Event& event);
    
    void StartNewGame();
    void LoadLevel(int levelIndex);
    void CheckWinCondition();
    
    static const int SCREEN_WIDTH = 800;
    static const int SCREEN_HEIGHT = 600;
    static const int FPS = 60;
    
    SDL_Window* m_window;
    SDL_Renderer* m_renderer;
    
    bool m_running;
    GameState m_currentState;
    int m_currentLevel;
    
    // Game objects
    std::unique_ptr<Player> m_player;
    std::vector<std::unique_ptr<Enemy>> m_enemies;
    std::unique_ptr<GameMap> m_gameMap;
    std::unique_ptr<HUD> m_hud;
    std::unique_ptr<AssetManager> m_assetManager;
    
    // Timing
    Uint32 m_lastTime;
    
    // Game progression
    bool m_hasKey;
    int m_score;
};