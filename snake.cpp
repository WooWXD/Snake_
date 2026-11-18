#include "snake.h"
#include "map.h"

Snake::Snake(int x, int y, int length)
{
    reset(x, y, length);
}

void Snake::reset(int x, int y, int length)
{
    body.clear();
    for (int i = 0; i < length; ++i)
        body.push_back({x - i, y}); // 頭朝右，身體往左延伸
    direction = {1, 0};
    pending = direction;
}

void Snake::set_direction(sf::Vector2i dir)
{
    // 不能直接掉頭撞進自己的脖子
    if (dir + direction == sf::Vector2i{0, 0})
        return;
    pending = dir;
}

sf::Vector2i Snake::get_direction() const { return direction; }
sf::Vector2i Snake::get_head() const { return body.front(); }
sf::Vector2i Snake::next_head() const { return body.front() + pending; }
std::size_t Snake::get_length() const { return body.size(); }

void Snake::move(bool grow)
{
    direction = pending;
    body.push_front(body.front() + direction);
    if (!grow)
        body.pop_back();
}

bool Snake::hits_self() const
{
    for (std::size_t i = 1; i < body.size(); ++i)
        if (body[i] == body.front())
            return true;
    return false;
}

bool Snake::occupies(sf::Vector2i pos) const
{
    for (const auto &p : body)
        if (p == pos)
            return true;
    return false;
}

void Snake::draw(sf::RenderWindow &window, const Map &map) const
{
    const float cs = map.get_cell_size();
    sf::RectangleShape seg({cs - 2.f, cs - 2.f});
    for (std::size_t i = 0; i < body.size(); ++i)
    {
        seg.setFillColor(i == 0 ? sf::Color(120, 230, 120) : sf::Color(60, 180, 75));
        seg.setPosition({static_cast<float>(body[i].x) * cs + 1.f, static_cast<float>(body[i].y) * cs + 1.f});
        window.draw(seg);
    }
}
