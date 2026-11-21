#ifndef GAME_H
#define GAME_H

#include <SFML/Graphics.hpp>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "apple.h"
#include "difficulty.h"
#include "map.h"
#include "snake.h"

// 整個遊戲：狀態機（選單 / 遊戲中 / 結束）、輸入、更新、繪製
// 所有狀態都是 private，外部只能呼叫 run()
class Game
{
public:
    Game();
    void run();

private:
    enum class State
    {
        Menu,
        Playing,
        GameOver
    };

    // ---- 流程 ----
    void start_round();
    void handle_key(sf::Keyboard::Key key);
    void update(float dt);
    void step();
    void end_round();

    // ---- 繪製 ----
    void render();
    void render_menu();
    void render_hud();
    void render_game_over();
    void draw_text(const std::string &text, sf::Vector2f pos, unsigned size,
                   sf::Color color, bool centered = true);
    void update_title();

    const Difficulty &difficulty() const;
    float current_speed() const;

    // 宣告順序 = 建構順序：window 需要 map 的尺寸
    Map map;
    sf::RenderWindow window;
    Snake snake;
    Apple apple;

    std::vector<std::unique_ptr<Difficulty>> difficulties;
    std::size_t selected = 1; // 預設 Normal

    std::optional<sf::Font> font; // 找不到字型時只用標題列顯示資訊

    State state = State::Menu;
    std::size_t score = 0;
    float play_time = 0.f; // 本局遊玩秒數（加速系統依據）
    float accumulator = 0.f;
    bool won = false;
};

#endif
