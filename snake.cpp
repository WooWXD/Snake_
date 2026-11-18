#include "snake.h"
#include <SFML/Graphics.hpp>
#include <utility>
using namespace std;
Snake::Snake(unsigned x, unsigned y, unsigned mp_size)
{
    now_x = x;
    now_y = y;
    map_size = mp_size;
    direction = 0;
}

std::pair<unsigned, unsigned> Snake::get_position(){
    return {now_x, now_y};
}

unsigned Snake::get_direction(){
    sf::Event event;
    while (window.pollEvent(event))
    {
        // 偵測視窗關閉事件
        if (event.type == sf::Event::Closed)
        {
            window.close();
        }

        // 偵測「按鍵按下」的事件
        if (event.type == sf::Event::KeyPressed)
        {
            // 判斷具體是哪個按鍵
            if (event.key.code == sf::Keyboard::Up)
            {
                // 執行往上的邏輯
                direction = UP;
            }
            else if (event.key.code == sf::Keyboard::Down)
            {
                // 執行往下的邏輯
                direction = DOWN;
            }
        }
    }
}