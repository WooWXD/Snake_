#ifndef GAME_OBJECT_H
#define GAME_OBJECT_H

#include <SFML/Graphics.hpp>
#include "map.h"

// 地圖上可被繪製的物件（Snake、Apple 都繼承它）
// Game 透過 const GameObject* 呼叫 draw()，由多型決定實際的畫法
class GameObject
{
public:
    virtual ~GameObject() = default;
    virtual void draw(sf::RenderWindow &window, const Map &map) const = 0;

protected:
    // 共用工具：格子座標 → 像素座標（加上 padding 內縮）
    static sf::Vector2f to_pixel(sf::Vector2i cell, const Map &map, float padding = 0.f)
    {
        const float cs = map.get_cell_size();
        return {static_cast<float>(cell.x) * cs + padding, static_cast<float>(cell.y) * cs + padding};
    }
};

#endif
