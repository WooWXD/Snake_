#ifndef APPLE_H
#define APPLE_H

#include <SFML/Graphics.hpp>
#include <random>
#include "game_object.h"

class Snake;

// 蘋果：位置與隨機重生（不會生在蛇身上）
class Apple : public GameObject
{
public:
    Apple();

    sf::Vector2i get_position() const;

    // 在地圖空格隨機重生；地圖已滿時回傳 false
    bool respawn(const Map &map, const Snake &snake);

    void draw(sf::RenderWindow &window, const Map &map) const override;

private:
    sf::Vector2i position;
    std::mt19937 rng;
};

#endif
