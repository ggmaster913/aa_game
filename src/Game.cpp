#include "Game.hpp"
#include <cmath>
#include <optional>
#include <algorithm>
#include <string_view>

static sf::String u8(const char* s) {
    std::string_view sv(s);
    return sf::String::fromUtf8(sv.begin(), sv.end());
}
static sf::String u8(const std::string& s) {
    return sf::String::fromUtf8(s.begin(), s.end());
}

Game::Game()
    : m_window(sf::VideoMode(sf::Vector2u(kWidth, kHeight)), u8("ПВО / Anti-Air Defense"))
    , m_audio(m_resources) {
    m_window.setFramerateLimit(120);

    // --- Загрузка ресурсов (всё опционально) ---
    // Шрифт: пробуем несколько типичных путей. Если нет — UI без текста кнопок,
    // но игра не падает.
    m_fontLoaded = m_resources.loadFont("main", "assets/fonts/main.ttf");
    if (!m_fontLoaded) {
        // Запасные системные пути (Linux).
        const char* candidates[] = {
            "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
            "/usr/share/fonts/TTF/DejaVuSans.ttf"
        };
        for (const char* p : candidates) {
            if (m_resources.loadFont("main", p)) { m_fontLoaded = true; break; }
        }
    }

    // Звуки (опциональны).
    m_resources.loadSound("shoot",   "assets/sounds/shoot.wav");
    m_resources.loadSound("hit",     "assets/sounds/hit.wav");
    m_resources.loadSound("destroy", "assets/sounds/destroy.wav");
    m_resources.loadSound("lose",    "assets/sounds/lose.wav");
    m_resources.loadSound("win",     "assets/sounds/win.wav");
    m_resources.loadSound("bonus",   "assets/sounds/bonus.wav");

    // Фон
    m_resources.loadTexture("bg_game", "assets/textures/backgrounds/bg_game.png");
    // Пушки
    m_resources.loadTexture("cannon_normal",      "assets/textures/guns/gun_1face/gunner.png");
    m_resources.loadTexture("cannon_shoot",       "assets/textures/guns/gun_1face/gunner_shootting.png");
    m_resources.loadTexture("cannon_bonus",       "assets/textures/guns/gun_2face/gunner_2face.png");
    m_resources.loadTexture("cannon_bonus_shoot", "assets/textures/guns/gun_2face/gunner_2face_shooting.png");
    // Снаряды
    m_resources.loadTexture("bullet_normal",      "assets/textures/bullets/bullet.png");
    m_resources.loadTexture("bullet_explosive",   "assets/textures/bullets/bullet_red.png");
    // Взрывы
    m_resources.loadTexture("explosion",          "assets/textures/explosions/explosion.png");
    // Самолёты (3 кадра анимации каждый)
    m_resources.loadTexture("plane1_0", "assets/textures/planes/plane1/1.png");
    m_resources.loadTexture("plane1_1", "assets/textures/planes/plane1/2.png");
    m_resources.loadTexture("plane1_2", "assets/textures/planes/plane1/3.png");
    m_resources.loadTexture("plane2_0", "assets/textures/planes/plane2/1 (2).png");
    m_resources.loadTexture("plane2_1", "assets/textures/planes/plane2/2 (2).png");
    m_resources.loadTexture("plane2_2", "assets/textures/planes/plane2/3 (2).png");
    m_resources.loadTexture("plane3_0", "assets/textures/planes/plane3/1 (3).png");
    m_resources.loadTexture("plane3_1", "assets/textures/planes/plane3/2 (3).png");
    m_resources.loadTexture("plane3_2", "assets/textures/planes/plane3/3 (3).png");

    buildMenus();
}

void Game::buildMenus() {
    if (!m_fontLoaded) return; // без шрифта кнопки не строим (но игра идёт)

    const sf::Font& font = *m_resources.getFont("main");
    sf::Vector2f size(220.f, 60.f);
    float cx = kWidth / 2.f - size.x / 2.f;

    // --- Главное меню ---
    Button start(font, u8("СТАРТ"), sf::Vector2f(cx, 320.f), size);
    start.setCallback([this]() { startNewGame(); });
    Button quit(font, u8("ВЫХОД"), sf::Vector2f(cx, 410.f), size);
    quit.setCallback([this]() { m_window.close(); });
    m_menuButtons.push_back(std::move(start));
    m_menuButtons.push_back(std::move(quit));

    // --- Экран проигрыша ---
    Button restart(font, u8("РЕСТАРТ"), sf::Vector2f(cx, 360.f), size);
    restart.setCallback([this]() { startNewGame(); });
    Button quit2(font, u8("ВЫХОД"), sf::Vector2f(cx, 450.f), size);
    quit2.setCallback([this]() { m_window.close(); });
    m_gameOverButtons.push_back(std::move(restart));
    m_gameOverButtons.push_back(std::move(quit2));

    // --- Экран выигрыша ---
    Button restart2(font, u8("РЕСТАРТ"), sf::Vector2f(cx, 360.f), size);
    restart2.setCallback([this]() { startNewGame(); });
    Button quit3(font, u8("ВЫХОД"), sf::Vector2f(cx, 450.f), size);
    quit3.setCallback([this]() { m_window.close(); });
    m_victoryButtons.push_back(std::move(restart2));
    m_victoryButtons.push_back(std::move(quit3));
}

void Game::startNewGame() {
    m_aircrafts.clear();
    m_projectiles.clear();
    m_bonuses.clear();
    m_score = 0;

    m_cannon = std::make_unique<Cannon>(
        sf::Vector2f(50.f, kHeight / 2.f), static_cast<float>(kHeight),
        m_resources.getTexture("cannon_normal"),
        m_resources.getTexture("cannon_shoot"),
        m_resources.getTexture("cannon_bonus"),
        m_resources.getTexture("cannon_bonus_shoot"),
        m_resources.getTexture("bullet_normal"),
        m_resources.getTexture("bullet_explosive"));
    m_spawner = std::make_unique<SpawnManager>(
        sf::Vector2u(kWidth, kHeight), m_resources);
    m_spawner->reset();

    m_state = GameState::Playing;
}

void Game::run() {
    sf::Clock clock;
    while (m_window.isOpen()) {
        float dt = clock.restart().asSeconds();
        if (dt > 0.05f) dt = 0.05f; // защита от больших скачков (например, перетаскивание окна)
        processEvents();
        update(dt);
        render();
    }
}

void Game::processEvents() {
    // SFML 3: pollEvent возвращает std::optional<sf::Event>.
    while (const std::optional<sf::Event> event = m_window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            m_window.close();
        }

        // Клик мыши — для кнопок UI.
        if (const auto* mb = event->getIf<sf::Event::MouseButtonPressed>()) {
            if (mb->button == sf::Mouse::Button::Left) {
                sf::Vector2f mp(static_cast<float>(mb->position.x),
                                static_cast<float>(mb->position.y));
                if (m_state == GameState::MainMenu) {
                    for (auto& b : m_menuButtons) b.handleClick(mp);
                } else if (m_state == GameState::GameOver) {
                    for (auto& b : m_gameOverButtons) b.handleClick(mp);
                } else if (m_state == GameState::Victory) {
                    for (auto& b : m_victoryButtons) b.handleClick(mp);
                }
            }
        }

        // Клавиатура.
        if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
            if (m_state == GameState::Playing) {
                if (key->code == sf::Keyboard::Key::Space && m_cannon) {
                    auto shells = m_cannon->fire();
                    if (!shells.empty()) {
                        for (auto& s : shells) m_projectiles.push_back(std::move(s));
                        m_audio.play("shoot");
                    }
                }
            }
            if (key->code == sf::Keyboard::Key::Escape) {
                if (m_state == GameState::Playing) m_state = GameState::MainMenu;
            }
            // Запуск из меню также по Enter (если нет шрифта/кнопок).
            if (key->code == sf::Keyboard::Key::Enter) {
                if (m_state == GameState::MainMenu ||
                    m_state == GameState::GameOver ||
                    m_state == GameState::Victory) {
                    startNewGame();
                }
            }
        }
    }
}

void Game::update(float dt) {
    sf::Vector2f mousePos(
        static_cast<float>(sf::Mouse::getPosition(m_window).x),
        static_cast<float>(sf::Mouse::getPosition(m_window).y));

    switch (m_state) {
        case GameState::MainMenu:
            for (auto& b : m_menuButtons) b.update(mousePos);
            break;
        case GameState::Playing:
            updatePlaying(dt);
            break;
        case GameState::GameOver:
            for (auto& b : m_gameOverButtons) b.update(mousePos);
            break;
        case GameState::Victory:
            for (auto& b : m_victoryButtons) b.update(mousePos);
            break;
    }
}

void Game::updatePlaying(float dt) {
    if (!m_cannon || !m_spawner) return;

    // --- Управление пушкой (удержание клавиш) ---
    using K = sf::Keyboard::Key;
    if (sf::Keyboard::isKeyPressed(K::Up) || sf::Keyboard::isKeyPressed(K::W))
        m_cannon->moveUp(dt);
    if (sf::Keyboard::isKeyPressed(K::Down) || sf::Keyboard::isKeyPressed(K::S))
        m_cannon->moveDown(dt);

    // Автоповтор выстрела при удержании пробела.
    if (sf::Keyboard::isKeyPressed(K::Space)) {
        auto shells = m_cannon->fire();
        if (!shells.empty()) {
            for (auto& s : shells) m_projectiles.push_back(std::move(s));
            m_audio.play("shoot");
        }
    }

    m_cannon->update(dt);

    // --- Спавн ---
    m_spawner->update(dt, m_aircrafts, m_bonuses);

    // --- Обновление объектов ---
    for (auto& a : m_aircrafts) a->update(dt);
    for (auto& p : m_projectiles) p->update(dt, m_aircrafts);
    for (auto& b : m_bonuses) b->update(dt);

    // --- Проигрыш: самолёт пересёк левую границу ---
    for (auto& a : m_aircrafts) {
        if (a->crossedLeftBorder()) {
            m_audio.play("lose");
            m_state = GameState::GameOver;
            return;
        }
    }

    // --- Столкновения ---
    handleCollisions();
    if (m_state != GameState::Playing) return;

    // --- Очистка вышедших за экран / отработавших снарядов ---
    auto offscreen = [this](float x) {
        return x < -50.f || x > static_cast<float>(kWidth) + 100.f;
    };
    m_projectiles.erase(
        std::remove_if(m_projectiles.begin(), m_projectiles.end(),
            [&](const std::unique_ptr<Projectile>& p) {
                return p->isExpired() ||
                       p->getPosition().y < -50.f ||
                       p->getPosition().y > static_cast<float>(kHeight) + 50.f ||
                       offscreen(p->getPosition().x);
            }),
        m_projectiles.end());

    // Взрывы
    for (auto& e : m_explosions) e.timer += dt;
    m_explosions.erase(std::remove_if(m_explosions.begin(), m_explosions.end(),
        [](const Explosion& e) { return e.timer >= Explosion::duration; }),
        m_explosions.end());

    // Бонусы, ушедшие за левый край.
    m_bonuses.erase(
        std::remove_if(m_bonuses.begin(), m_bonuses.end(),
            [](const std::unique_ptr<Bonus>& b) {
                return b->crossedLeftBorder() || b->isCollected();
            }),
        m_bonuses.end());

    // --- Победа по очкам ---
    if (m_score >= m_targetScore) {
        m_audio.play("win");
        m_state = GameState::Victory;
    }
}

bool Game::circlesOverlap(const sf::Vector2f& a, float ra,
                          const sf::Vector2f& b, float rb) const {
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float rr = ra + rb;
    return (dx * dx + dy * dy) <= (rr * rr);
}

void Game::detonateExplosive(const sf::Vector2f& center, float radius, int damage) {
    for (auto& a : m_aircrafts) {
        if (a->isDestroyed()) continue;
        if (circlesOverlap(center, radius, a->getPosition(), a->getRadius())) {
            if (a->takeDamage(damage)) {
                m_score += a->getScoreValue();
                m_audio.play("destroy");
                m_explosions.push_back({a->getPosition(), 0.f});
            }
        }
    }
}

void Game::handleCollisions() {
    if (!m_cannon) return;

    // --- Снаряд <-> самолёт ---
    for (auto& p : m_projectiles) {
        if (p->isExpired()) continue;
        for (auto& a : m_aircrafts) {
            if (a->isDestroyed()) continue;
            if (circlesOverlap(p->getPosition(), p->getRadius(),
                               a->getPosition(), a->getRadius())) {
                m_audio.play("hit");

                if (p->isExplosive()) {
                    detonateExplosive(p->getPosition(), p->getExplosionRadius(),
                                      p->getDamage());
                    m_explosions.push_back({p->getPosition(), 0.f});
                } else {
                    if (a->takeDamage(p->getDamage())) {
                        m_score += a->getScoreValue();
                        m_audio.play("destroy");
                        m_explosions.push_back({a->getPosition(), 0.f});
                    }
                }
                p->markExpired();
                break; // снаряд израсходован
            }
        }
    }

    // --- Снаряд <-> бонус (подбор снарядом) ---
    for (auto& p : m_projectiles) {
        if (p->isExpired()) continue;
        for (auto& b : m_bonuses) {
            if (b->isCollected()) continue;
            if (circlesOverlap(p->getPosition(), p->getRadius(),
                               b->getPosition(), b->getRadius())) {
                applyBonus(b->getType());
                b->collect();
                m_audio.play("bonus");
                // снаряд не расходуется на бонусе (можно изменить при желании)
            }
        }
    }

    // --- Пушка <-> бонус (подбор пушкой) ---
    for (auto& b : m_bonuses) {
        if (b->isCollected()) continue;
        if (circlesOverlap(m_cannon->getPosition(), m_cannon->getRadius(),
                           b->getPosition(), b->getRadius())) {
            applyBonus(b->getType());
            b->collect();
            m_audio.play("bonus");
        }
    }

    // --- Удаляем уничтоженные самолёты ---
    m_aircrafts.erase(
        std::remove_if(m_aircrafts.begin(), m_aircrafts.end(),
            [](const std::unique_ptr<Aircraft>& a) { return a->isDestroyed(); }),
        m_aircrafts.end());

    // --- Пушка <-> самолёт (проигрыш при столкновении) ---
    for (auto& a : m_aircrafts) {
        if (circlesOverlap(m_cannon->getPosition(), m_cannon->getRadius(),
                           a->getPosition(), a->getRadius())) {
            bool destroyed = m_cannon->takeDamage(99); // прямое столкновение фатально
            a->takeDamage(999);
            if (destroyed) {
                m_audio.play("lose");
                m_state = GameState::GameOver;
                return;
            }
        }
    }
}

void Game::applyBonus(BonusType type) {
    if (!m_cannon) return;
    switch (type) {
        case BonusType::ExplosiveAmmo: m_cannon->activateBonus(ShellType::Explosive);  break;
        case BonusType::HomingAmmo:    m_cannon->activateBonus(ShellType::Homing);     break;
        case BonusType::DoubleShot:    m_cannon->activateBonus(ShellType::DoubleShot); break;
    }
}

void Game::render() {
    m_window.clear(sf::Color(20, 24, 40)); // тёмно-синее небо

    switch (m_state) {
        case GameState::MainMenu: renderMenu();    break;
        case GameState::Playing:  renderPlaying(); break;
        case GameState::GameOver: renderGameOver();break;
        case GameState::Victory:  renderVictory(); break;
    }

    m_window.display();
}

void Game::renderMenu() {
    drawBackground(sf::Color(100, 120, 160)); // синеватый оттенок для меню
    if (m_fontLoaded) {
        const sf::Font& font = *m_resources.getFont("main");
        sf::Text title(font, u8("ПВО — ЗЕНИТНАЯ ОБОРОНА"), 48);
        title.setFillColor(sf::Color::White);
        sf::FloatRect tb = title.getLocalBounds();
        title.setOrigin(sf::Vector2f(tb.position.x + tb.size.x / 2.f,
                                     tb.position.y + tb.size.y / 2.f));
        title.setPosition(sf::Vector2f(kWidth / 2.f, 180.f));
        m_window.draw(title);

        sf::Text hint(font, u8("Стрелки/W,S — движение   Пробел — выстрел"), 20);
        hint.setFillColor(sf::Color(180, 180, 200));
        sf::FloatRect hb = hint.getLocalBounds();
        hint.setOrigin(sf::Vector2f(hb.position.x + hb.size.x / 2.f, 0.f));
        hint.setPosition(sf::Vector2f(kWidth / 2.f, 250.f));
        m_window.draw(hint);

        for (auto& b : m_menuButtons) b.draw(m_window);
    }
    // Без шрифта: подсказка — нажмите Enter (обрабатывается в событиях).
}

void Game::renderPlaying() {
    drawBackground();
    for (auto& a : m_aircrafts) a->draw(m_window);
    for (auto& p : m_projectiles) p->draw(m_window);
    for (auto& b : m_bonuses) b->draw(m_window);
    if (m_cannon) m_cannon->draw(m_window);

    const sf::Texture* expTex = m_resources.getTexture("explosion");
    if (expTex) {
        float texW = static_cast<float>(expTex->getSize().x);
        float texH = static_cast<float>(expTex->getSize().y);
        for (const auto& e : m_explosions) {
            float t = e.timer / Explosion::duration;
            sf::Sprite sprite(*expTex);
            float size = 60.f + t * 140.f;
            sprite.setScale(sf::Vector2f(size / texW, size / texH));
            sprite.setOrigin(sf::Vector2f(texW / 2.f, texH / 2.f));
            sprite.setPosition(e.position);
            sprite.setColor(sf::Color(255, 255, 255, static_cast<std::uint8_t>(255 * (1.f - t))));
            m_window.draw(sprite);
        }
    }

    drawHUD();
}

void Game::drawBackground(sf::Color tint) {
    const sf::Texture* tex = m_resources.getTexture("bg_game");
    if (!tex) return;
    sf::Sprite bg(*tex);
    float texW = static_cast<float>(tex->getSize().x);
    float texH = static_cast<float>(tex->getSize().y);
    bg.setScale(sf::Vector2f(kWidth / texW, kHeight / texH));
    bg.setColor(tint);
    m_window.draw(bg);
}

void Game::drawHUD() {
    if (!m_fontLoaded || !m_cannon) return;
    const sf::Font& font = *m_resources.getFont("main");

    sf::Text score(font, u8("Очки: " + std::to_string(m_score) +
                          " / " + std::to_string(m_targetScore)), 22);
    score.setFillColor(sf::Color::White);
    score.setPosition(sf::Vector2f(16.f, 12.f));
    m_window.draw(score);

    sf::Text hp(font, u8("HP пушки: " + std::to_string(m_cannon->getHP()) +
                      " / " + std::to_string(m_cannon->getMaxHP())), 22);
    hp.setFillColor(sf::Color(120, 220, 140));
    hp.setPosition(sf::Vector2f(16.f, 42.f));
    m_window.draw(hp);

    float bonusLeft = m_cannon->getBonusTimeLeft();
    std::string shellName;
    switch (m_cannon->getShellType()) {
        case ShellType::Normal:    shellName = "обычный"; break;
        case ShellType::Explosive: shellName = "фугасный [" +
            std::to_string(static_cast<int>(std::ceil(bonusLeft))) + "с]"; break;
        case ShellType::Homing:    shellName = "самонаводящийся [" +
            std::to_string(static_cast<int>(std::ceil(bonusLeft))) + "с]"; break;
        case ShellType::DoubleShot: shellName = "двойной [" +
            std::to_string(static_cast<int>(std::ceil(bonusLeft))) + "с]"; break;
    }
    sf::Text shell(font, u8("Снаряд: " + shellName), 22);
    shell.setFillColor(sf::Color(200, 200, 255));
    shell.setPosition(sf::Vector2f(16.f, 72.f));
    m_window.draw(shell);
}

void Game::renderGameOver() {
    drawBackground(sf::Color(180, 80, 80)); // красный оттенок для поражения
    if (!m_fontLoaded) return;
    const sf::Font& font = *m_resources.getFont("main");
    sf::Text title(font, u8("ПОРАЖЕНИЕ"), 56);
    title.setFillColor(sf::Color(230, 80, 80));
    sf::FloatRect tb = title.getLocalBounds();
    title.setOrigin(sf::Vector2f(tb.position.x + tb.size.x / 2.f,
                                 tb.position.y + tb.size.y / 2.f));
    title.setPosition(sf::Vector2f(kWidth / 2.f, 220.f));
    m_window.draw(title);

    sf::Text sc(font, u8("Очки: " + std::to_string(m_score)), 28);
    sc.setFillColor(sf::Color::White);
    sf::FloatRect sb = sc.getLocalBounds();
    sc.setOrigin(sf::Vector2f(sb.position.x + sb.size.x / 2.f, 0.f));
    sc.setPosition(sf::Vector2f(kWidth / 2.f, 290.f));
    m_window.draw(sc);

    for (auto& b : m_gameOverButtons) b.draw(m_window);
}

void Game::renderVictory() {
    drawBackground(sf::Color(80, 200, 120)); // зелёный оттенок для победы
    if (!m_fontLoaded) return;
    const sf::Font& font = *m_resources.getFont("main");
    sf::Text title(font, u8("ПОБЕДА!"), 56);
    title.setFillColor(sf::Color(120, 230, 140));
    sf::FloatRect tb = title.getLocalBounds();
    title.setOrigin(sf::Vector2f(tb.position.x + tb.size.x / 2.f,
                                 tb.position.y + tb.size.y / 2.f));
    title.setPosition(sf::Vector2f(kWidth / 2.f, 220.f));
    m_window.draw(title);

    sf::Text sc(font, u8("Очки: " + std::to_string(m_score)), 28);
    sc.setFillColor(sf::Color::White);
    sf::FloatRect sb = sc.getLocalBounds();
    sc.setOrigin(sf::Vector2f(sb.position.x + sb.size.x / 2.f, 0.f));
    sc.setPosition(sf::Vector2f(kWidth / 2.f, 290.f));
    m_window.draw(sc);

    for (auto& b : m_victoryButtons) b.draw(m_window);
}
