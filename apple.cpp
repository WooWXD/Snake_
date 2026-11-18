#include "apple.h"
#include "map.h"
#include "snake.h"
#include <vector>

Apple::Apple() : position{0, 0}, rng(std::random_device{}()) {}

sf::Vector2i Apple::get_position() const { return position; }

bool Apple::respawn(const Map &map, const Snake &snake)
{
    std::vector<sf::Vector2i> free_cells;
    for (int y = 0; y < map.get_height(); ++y)
        for (int x = 0; x < map.get_width(); ++x)
            if (!snake.occupies({x, y}))
                free_cells.push_back({x, y});

    if (free_cells.empty())
        return false;

    std::uniform_int_distribution<std::size_t> dist(0, free_cells.size() - 1);
    position = free_cells[dist(rng)];
    return true;
}

void Apple::draw(sf::RenderWindow &window, const Map &map) const
{
    const float cs = map.get_cell_size();
    const float r = cs / 2.f - 3.f;
    sf::CircleShape shape(r);
    shape.setFillColor(sf::Color(220, 60, 60));
    shape.setPosition({static_cast<float>(position.x) * cs + 3.f, static_cast<float>(position.y) * cs + 3.f});
    window.draw(shape);
}
