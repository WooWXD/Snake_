#ifndef SNAKE_H
#define SNAKE_H

#include <SFML/Graphics.hpp>
#include <deque>
#include "game_object.h"

// 蛇：身體座標、移動方向、成長與自撞判斷
class Snake : public GameObject
{
public:
    Snake(int x = 0, int y = 0, int length = 3);

    void reset(int x, int y, int length = 3);

    // 設定下一步方向（不允許直接反向）
    void set_direction(sf::Vector2i dir);
    sf::Vector2i get_direction() const;

    sf::Vector2i get_head() const;
    sf::Vector2i next_head() const;
    std::size_t get_length() const;

    // 往前走一格；grow 為 true 時尾巴不縮短
    void move(bool grow);

    bool hits_self() const;
    bool occupies(sf::Vector2i pos) const;

    void draw(sf::RenderWindow &window, const Map &map) const override;

private:
    std::deque<sf::Vector2i> body; // body.front() 是頭
    sf::Vector2i direction;        // 上一次實際移動的方向
    sf::Vector2i pending;          // 下一次 tick 要使用的方向
};

#endif
