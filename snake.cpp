#include "snake.h"
using namespace std;
Snake::Snake(unsigned x, unsigned y, unsigned mp_size)
{
    now_x = x;
    now_y = y;
    map_size = mp_size;
}

std::pair<unsigned, unsigned> Snake::get_position(){
    return {now_x, now_y};
}