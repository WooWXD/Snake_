#include "game.h"

#include <algorithm>
#include <cstdio>
#include <filesystem>

namespace
{
const int GRID_W = 20;
const int GRID_H = 20;
const float CELL = 28.f;

// 依序嘗試常見的系統字型（Linux / Windows / macOS）；可放 assets/font.ttf 自訂
const char *FONT_PATHS[] = {
    "assets/font.ttf",
    "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
    "/usr/share/fonts/TTF/DejaVuSans.ttf",
    "/usr/share/fonts/dejavu/DejaVuSans.ttf",
    "/usr/share/fonts/dejavu-sans-fonts/DejaVuSans.ttf",
    "/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf",
    "/usr/share/fonts/liberation-sans/LiberationSans-Regular.ttf",
    "/usr/share/fonts/noto/NotoSans-Regular.ttf",
    "/usr/share/fonts/truetype/noto/NotoSans-Regular.ttf",
    "C:/Windows/Fonts/segoeui.ttf",
    "C:/Windows/Fonts/arial.ttf",
    "/System/Library/Fonts/Supplemental/Arial.ttf",
};

std::string fmt(const char *format, double v)
{
    char buf[32];
    std::snprintf(buf, sizeof(buf), format, v);
    return buf;
}
} // namespace

Game::Game()
    : map(GRID_W, GRID_H, CELL),
      window(sf::VideoMode(map.pixel_size()), "Snake", sf::Style::Titlebar | sf::Style::Close),
      snake(GRID_W / 2, GRID_H / 2),
      difficulties(make_all_difficulties())
{
    window.setFramerateLimit(60);
    for (const char *path : FONT_PATHS)
    {
        std::error_code ec;
        if (!std::filesystem::exists(path, ec))
            continue;
        sf::Font f;
        if (f.openFromFile(path))
        {
            font = std::move(f);
            break;
        }
    }
    update_title();
}

const Difficulty &Game::difficulty() const { return *difficulties[selected]; }

float Game::current_speed() const { return difficulty().speed_at(play_time); }

// ============================ 主迴圈 ============================
void Game::run()
{
    sf::Clock clock;
    while (window.isOpen())
    {
        while (const std::optional<sf::Event> event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
            else if (const auto *key = event->getIf<sf::Event::KeyPressed>())
                handle_key(key->code);
        }

        // 視窗被拖曳等造成的長暫停不要一次補太多步
        update(std::min(clock.restart().asSeconds(), 0.25f));
        render();
    }
}

// ============================ 輸入 ============================
void Game::handle_key(sf::Keyboard::Key key)
{
    using K = sf::Keyboard::Key;
    const std::size_t n = difficulties.size();

    switch (state)
    {
    case State::Menu:
        if (key == K::Up || key == K::W)
            selected = (selected + n - 1) % n;
        else if (key == K::Down || key == K::S)
            selected = (selected + 1) % n;
        else if (const int idx = static_cast<int>(key) - static_cast<int>(K::Num1);
                 idx >= 0 && idx < static_cast<int>(n))
        {
            selected = static_cast<std::size_t>(idx);
            start_round();
            return;
        }
        else if (key == K::Enter || key == K::Space)
        {
            start_round();
            return;
        }
        else if (key == K::Escape)
            window.close();
        update_title();
        break;

    case State::Playing:
        if (key == K::Up || key == K::W)
            snake.set_direction({0, -1});
        else if (key == K::Down || key == K::S)
            snake.set_direction({0, 1});
        else if (key == K::Left || key == K::A)
            snake.set_direction({-1, 0});
        else if (key == K::Right || key == K::D)
            snake.set_direction({1, 0});
        else if (key == K::Escape)
        {
            state = State::Menu;
            update_title();
        }
        break;

    case State::GameOver:
        if (key == K::R || key == K::Space || key == K::Enter)
            start_round();
        else if (key == K::M || key == K::Escape || key == K::Backspace)
        {
            state = State::Menu;
            update_title();
        }
        break;
    }
}

// ============================ 更新 ============================
void Game::start_round()
{
    snake.reset(GRID_W / 2, GRID_H / 2);
    apple.respawn(map, snake);
    score = 0;
    play_time = 0.f;
    accumulator = 0.f;
    won = false;
    state = State::Playing;
    update_title();
}

void Game::update(float dt)
{
    if (state != State::Playing)
        return;

    play_time += dt;
    accumulator += dt;

    // 每一步都重新詢問難度物件「現在要多快」——多型決定有沒有上限
    while (state == State::Playing && accumulator >= difficulty().step_interval(play_time))
    {
        accumulator -= difficulty().step_interval(play_time);
        step();
    }
}

void Game::step()
{
    const sf::Vector2i next = snake.next_head();
    if (!map.contains(next))
    {
        end_round();
        return;
    }

    const bool eat = (next == apple.get_position());
    snake.move(eat);
    if (snake.hits_self())
    {
        end_round();
        return;
    }

    if (eat)
    {
        ++score;
        if (!apple.respawn(map, snake))
        {
            won = true; // 蛇填滿整張地圖
            end_round();
            return;
        }
        update_title();
    }
}

void Game::end_round()
{
    state = State::GameOver;
    update_title();
}

// ============================ 繪製 ============================
void Game::render()
{
    window.clear(sf::Color(20, 22, 27));

    if (state == State::Menu)
    {
        render_menu();
    }
    else
    {
        map.draw(window);

        // 多型：用基底類別指標統一繪製所有 GameObject
        const GameObject *objects[] = {&apple, &snake};
        for (const GameObject *obj : objects)
            obj->draw(window, map);

        render_hud();
        if (state == State::GameOver)
            render_game_over();
    }

    window.display();
}

void Game::render_menu()
{
    const sf::Vector2f size(map.pixel_size());
    const float cx = size.x / 2.f;

    draw_text("SNAKE", {cx, size.y * 0.16f}, 56, sf::Color::White);
    draw_text("Select difficulty", {cx, size.y * 0.28f}, 22, sf::Color(180, 180, 190));

    const float box_w = size.x * 0.7f;
    const float box_h = 56.f;
    const float top = size.y * 0.36f;

    for (std::size_t i = 0; i < difficulties.size(); ++i)
    {
        const Difficulty &d = *difficulties[i]; // 多型：name() / color() / max_speed()
        const bool sel = (i == selected);
        const float y = top + static_cast<float>(i) * (box_h + 12.f);

        sf::RectangleShape box({box_w, box_h});
        box.setPosition({cx - box_w / 2.f, y});
        sf::Color fill = d.color();
        fill.a = sel ? 255 : 70;
        box.setFillColor(fill);
        box.setOutlineThickness(sel ? 3.f : 0.f);
        box.setOutlineColor(sf::Color::White);
        window.draw(box);

        const std::string cap = d.max_speed() > 0.f ? fmt("%.0f", d.max_speed()) : "no limit";
        const std::string info = "speed " + fmt("%.0f", d.get_base_speed()) + " -> " + cap;
        draw_text(std::to_string(i + 1) + ".  " + d.name(), {cx - box_w / 2.f + 18.f, y + 14.f}, 24,
                  sf::Color::White, false);
        draw_text(info, {cx + box_w / 2.f - 160.f, y + 19.f}, 16, sf::Color(235, 235, 235), false);
    }

    draw_text("Up/Down select   Enter start   1-4 quick start   Esc quit",
              {cx, size.y * 0.93f}, 15, sf::Color(150, 150, 160));
}

void Game::render_hud()
{
    const Difficulty &d = difficulty();
    const std::string hud = d.name() + "   Score " + std::to_string(score) + "   Speed " +
                            fmt("%.1f", current_speed()) + "   Time " + fmt("%.0fs", play_time);

    sf::RectangleShape bar({static_cast<float>(map.pixel_size().x), 30.f});
    bar.setFillColor(sf::Color(0, 0, 0, 120));
    window.draw(bar);
    draw_text(hud, {10.f, 5.f}, 17, d.color(), false);
}

void Game::render_game_over()
{
    const sf::Vector2f size(map.pixel_size());
    sf::RectangleShape overlay(size);
    overlay.setFillColor(won ? sf::Color(0, 120, 0, 140) : sf::Color(120, 0, 0, 140));
    window.draw(overlay);

    draw_text(won ? "YOU WIN!" : "GAME OVER", {size.x / 2.f, size.y * 0.38f}, 52, sf::Color::White);
    draw_text("Score " + std::to_string(score) + "   Time " + fmt("%.0fs", play_time),
              {size.x / 2.f, size.y * 0.50f}, 24, sf::Color::White);
    draw_text("R / Enter  restart      M / Esc  menu", {size.x / 2.f, size.y * 0.60f}, 18,
              sf::Color(230, 230, 230));
}

void Game::draw_text(const std::string &text, sf::Vector2f pos, unsigned size, sf::Color color,
                     bool centered)
{
    if (!font)
        return;
    sf::Text t(*font, text, size);
    t.setFillColor(color);
    if (centered)
    {
        const sf::FloatRect b = t.getLocalBounds();
        t.setOrigin({b.position.x + b.size.x / 2.f, b.position.y + b.size.y / 2.f});
    }
    t.setPosition(pos);
    window.draw(t);
}

// 標題列：沒有字型時也能看到所有資訊
void Game::update_title()
{
    std::string t = "Snake  |  " + difficulty().name();
    switch (state)
    {
    case State::Menu:
        t += "  |  Up/Down choose difficulty, Enter start";
        break;
    case State::Playing:
        t += "  |  Score: " + std::to_string(score);
        break;
    case State::GameOver:
        t += "  |  Score: " + std::to_string(score) + (won ? "  |  YOU WIN" : "  |  GAME OVER") +
             " - R restart, M menu";
        break;
    }
    window.setTitle(t);
}
