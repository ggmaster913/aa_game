#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include "ResourceManager.hpp"
#include "AudioManager.hpp"
#include "Cannon.hpp"
#include "Aircraft.hpp"
#include "Projectile.hpp"
#include "Bonus.hpp"
#include "Button.hpp"
#include "SpawnManager.hpp"

// Состояния игры (State Machine).
enum class GameState {
    MainMenu,
    Playing,
    GameOver,
    Victory
};

// Главный класс. Содержит окно, главный цикл, обработку событий,
// машину состояний и все игровые объекты.
class Game {
public:
    Game();
    void run();

private:
    // --- Цикл ---
    void processEvents();
    void update(float dt);
    void render();

    // --- Состояния ---
    void updatePlaying(float dt);
    void renderMenu();
    void renderPlaying();
    void renderGameOver();
    void renderVictory();

    void startNewGame();
    void buildMenus();

    // --- Игровая логика ---
    void handleCollisions();
    void detonateExplosive(const sf::Vector2f& center, float radius, int damage);
    void applyBonus(BonusType type);

    bool circlesOverlap(const sf::Vector2f& a, float ra,
                        const sf::Vector2f& b, float rb) const;

    // --- HUD ---
    void drawHUD();
    void drawBackground(sf::Color tint = sf::Color::White);

    sf::RenderWindow m_window;
    sf::View m_view;

    ResourceManager m_resources;
    AudioManager m_audio;

    GameState m_state = GameState::MainMenu;

    std::unique_ptr<Cannon> m_cannon;
    std::unique_ptr<SpawnManager> m_spawner;
    std::vector<std::unique_ptr<Aircraft>> m_aircrafts;
    std::vector<std::unique_ptr<Projectile>> m_projectiles;
    std::vector<std::unique_ptr<Bonus>> m_bonuses;

    std::vector<Button> m_menuButtons;
    std::vector<Button> m_gameOverButtons;
    std::vector<Button> m_victoryButtons;

    struct Explosion {
        sf::Vector2f position;
        float timer = 0.f;
        static constexpr float duration = 0.6f;
    };
    std::vector<Explosion> m_explosions;

    int m_score = 0;
    int m_targetScore = 30;
    bool m_fontLoaded = false;

    static constexpr unsigned kWidth = 1024;
    static constexpr unsigned kHeight = 720;
};
