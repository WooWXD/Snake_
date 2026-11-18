#ifndef MAP_H
#define MAP_H

#include <SFML/Graphics.hpp>

// 遊戲地圖：負責格子大小、邊界判斷與背景繪製
class Map
{
public:
    Map(int width = 20, int height = 20, float cell_size = 24.f);

    int get_width() const;
    int get_height() const;
    float get_cell_size() const;

    // 座標是否在地圖內（撞牆判斷用）
    bool contains(sf::Vector2i pos) const;

    // 視窗像素尺寸
    sf::Vector2u pixel_size() const;

    void draw(sf::RenderWindow &window) const;

private:
    int width, height;
    float cell_size;
};

#endif
