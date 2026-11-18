#include <SFML/Graphics.hpp>
#include <optional>
#include <string>

#include "apple.h"
#include "map.h"
#include "snake.h"

namespace
{
const int GRID_W = 20;
const int GRID_H = 20;
const float CELL = 24.f;
const float START_STEP = 0.15f; // 每步秒數（越小越快）
const float MIN_STEP = 0.06f;

void update_title(sf::RenderWindow &window, std::size_t score, bool over)
{
    std::string t = "Snake  |  Score: " + std::to_string(score);
    if (over)
        t += "  |  GAME OVER - press R / Space to restart, Esc to quit";
    window.setTitle(t);
}
} // namespace

int main()
{
    Map map(GRID_W, GRID_H, CELL);
    Snake snake(GRID_W / 2, GRID_H / 2);
    Apple apple;
    apple.respawn(map, snake);

    sf::RenderWindow window(sf::VideoMode(map.pixel_size()), "Snake", sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(60);

    std::size_t score = 0;
    bool game_over = false;
    float step = START_STEP;
    float acc = 0.f;
    sf::Clock clock;
    update_title(window, score, game_over);

    auto restart = [&]()
    {
        snake.reset(GRID_W / 2, GRID_H / 2);
        apple.respawn(map, snake);
        score = 0;
        step = START_STEP;
        acc = 0.f;
        game_over = false;
        update_title(window, score, game_over);
    };

    while (window.isOpen())
    {
        // ---- 輸入 ----
        while (const std::optional<sf::Event> event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
            else if (const auto *key = event->getIf<sf::Event::KeyPressed>())
            {
                using K = sf::Keyboard::Key;
                switch (key->code)
                {
                case K::Up:    case K::W: snake.set_direction({0, -1}); break;
                case K::Down:  case K::S: snake.set_direction({0, 1});  break;
                case K::Left:  case K::A: snake.set_direction({-1, 0}); break;
                case K::Right: case K::D: snake.set_direction({1, 0});  break;
                case K::Escape: window.close(); break;
                case K::R: case K::Space:
                    if (game_over)
                        restart();
                    break;
                default: break;
                }
            }
        }

        // ---- 更新（固定節奏） ----
        acc += clock.restart().asSeconds();
        while (!game_over && acc >= step)
        {
            acc -= step;
            const sf::Vector2i next = snake.next_head();
            if (!map.contains(next))
            {
                game_over = true;
                update_title(window, score, game_over);
                break;
            }
            const bool eat = (next == apple.get_position());
            snake.move(eat);
            if (snake.hits_self())
            {
                game_over = true;
                update_title(window, score, game_over);
                break;
            }
            if (eat)
            {
                ++score;
                if (step > MIN_STEP)
                    step -= 0.005f;
                if (!apple.respawn(map, snake))
                    game_over = true; // 填滿地圖 = 獲勝
                update_title(window, score, game_over);
            }
        }

        // ---- 繪製 ----
        window.clear();
        map.draw(window);
        apple.draw(window, map);
        snake.draw(window, map);
        if (game_over)
        {
            sf::RectangleShape overlay(sf::Vector2f(map.pixel_size()));
            overlay.setFillColor(sf::Color(180, 0, 0, 90));
            window.draw(overlay);
        }
        window.display();
    }
    return 0;
}
