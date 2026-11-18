#include "map.h"

Map::Map(int w, int h, float cs) : width(w), height(h), cell_size(cs) {}

int Map::get_width() const { return width; }
int Map::get_height() const { return height; }
float Map::get_cell_size() const { return cell_size; }

bool Map::contains(sf::Vector2i pos) const
{
    return pos.x >= 0 && pos.x < width && pos.y >= 0 && pos.y < height;
}

sf::Vector2u Map::pixel_size() const
{
    return {static_cast<unsigned>(static_cast<float>(width) * cell_size),
            static_cast<unsigned>(static_cast<float>(height) * cell_size)};
}

void Map::draw(sf::RenderWindow &window) const
{
    // 棋盤格背景
    sf::RectangleShape cell({cell_size, cell_size});
    for (int y = 0; y < height; ++y)
    {
        for (int x = 0; x < width; ++x)
        {
            cell.setPosition({static_cast<float>(x) * cell_size, static_cast<float>(y) * cell_size});
            cell.setFillColor((x + y) % 2 == 0 ? sf::Color(40, 44, 52) : sf::Color(34, 38, 45));
            window.draw(cell);
        }
    }
}
